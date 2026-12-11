use anyhow::{Error, Result};
use cstr_core::CString;
use rclrs;
use mbmadmsgs;
use std::thread;
use std::time::Duration;
use std::env;                   // needed for CarOutputsExtList
use std::sync::{ Arc, Mutex };

// timeout detection
use std::sync::mpsc::{self, TryRecvError,TrySendError, Receiver, Sender};

// extern moduls
pub mod controller;             // find source file controller.rs
pub use self::controller::*;    // use trait of it
pub mod timeout;                // find source file timeout.rs
pub use self::timeout::*;       // use trait of it

// lttng
extern crate lttng_ust;
lttng_ust::import_tracepoints!(
    concat!(env!("OUT_DIR"), "/tracepoints.rs"),
    tracepoints
);

// start main function

fn main() -> Result<(), Error> {
    const CARID: u8 = 0;
    const SAMPLINGTIME: f32 = 22e-3; // [ s ]

    let args: Vec<CString> = env::args()
        .filter_map(|arg| CString::new(arg).ok())
        .collect();
    let context = rclrs::Context::default(args);
    let nodename = "carctrlrustnode".to_string();
    let mut node = context.create_node(&nodename)?;

    let publisher = node.create_publisher::<mbmadmsgs::msg::CarInputs>("mad/car0/carinputs", rclrs::QOS_PROFILE_DEFAULT)?;
    let mut msg_pub = mbmadmsgs::msg::CarInputs::default();

    let mut speedcontroller = SpeedControllerParam::new(SAMPLINGTIME);
    let mut timeoutparam = TimeOutParam::new();
    let vref = Arc::new(Mutex::<f32>::new(0.0));

    let (reset_tx, reset_rx): (Sender<bool>, Receiver<bool>) = mpsc::channel();
    let (timeout_tx, timeout_rx) = mpsc::sync_channel(1);
    let handle = thread::Builder::new().name("Timeout_CarOutputsExt".to_string());
    handle.spawn(move|| loop {
        match reset_rx.try_recv(){
            Ok(_) => {timeoutparam.reset();},
            Err(TryRecvError::Empty) => {timeoutparam.tick();},
            Err(TryRecvError::Disconnected) => {break;}
        }
        if timeoutparam.err { match timeout_tx.try_send(timeoutparam.err){
                                Ok(_) => {},// OK buffer is not full
                                Err(TrySendError::Full(_)) =>{},// No Error -> buffer is full
                                Err(TrySendError::Disconnected(_)) => {break;}};
                            }
    });

    let vref_controller = Arc::clone(&vref);
    let subscription = node.create_subscription::<mbmadmsgs::msg::CarOutputsExt, _>(
        "mad/car0/caroutputsext",
        rclrs::QOS_PROFILE_DEFAULT,
        move |msg_sub: &mbmadmsgs::msg::CarOutputsExt| {
            reset_tx.send(true).unwrap(); // confirmation of message received
            // calculate publisher
            let vref = vref_controller.lock().unwrap();
            msg_pub.carid = 0;
            tracepoints::my_first_rust_provider::my_first_tracepoint(42, "Pre-Controller" );
            msg_pub.pedals = speedcontroller.step(*vref, msg_sub.v);
            tracepoints::my_first_rust_provider::my_first_tracepoint(42, "Post-Controller" );
            msg_pub.steering = 1.5;
            msg_pub.opmode = 1;
            msg_pub.cmd = 1;
            publisher.publish(&msg_pub);
        },
    )?;

    let vref_maneuver = Arc::clone(&vref);
    let sub_maneuver = node.create_subscription::<mbmadmsgs::msg::DriveManeuver, _>(
        format!("/mad/car{}/maneuver", CARID).as_str(),
        rclrs::QOS_PROFILE_DEFAULT,
        move |msg_sub: &mbmadmsgs::msg::DriveManeuver| {
            let mut vref = vref_maneuver.lock().unwrap();
            *vref = msg_sub.vmax;
    })?;

    // ####################################################
    // Try using CarOutputsExtList instead of CarOutputsExt
    // Status: By definition, arrays have a length defined at compile time.
    // A variable (because it can vary) is not known at compile time.
    // The compiler would not know how much space to allocate on the stack to provide storage for the array.
    // ToDo: Modification of ros2_rust git repo needed to handle variable size messages:
    // 1) https://doc.rust-lang.org/std/marker/trait.Sized.html#
    // 2) https://doc.rust-lang.org/alloc///
    // 3) CarOutputsExtList size currently manipulated to size 3 -> Have a look in the *.msg file
    // ####################################################

    let subscription = node.create_subscription::<mbmadmsgs::msg::CarOutputsExtList, _>(
        "/mad/locate/caroutputsext",
        rclrs::QOS_PROFILE_PARAMETERS,
        move |msg_sub2: &mbmadmsgs::msg::CarOutputsExtList| {
            for car in &msg_sub2.list {
                if car.carid == CARID {
                    println!("Received '/mad/locate/CarOutputsExtList'");
                };
            }

        }
    )?;

    while context.ok()? {
        match timeout_rx.try_recv() {
            Ok(err) => {if err {println!("Timeout of CarOutputsExt detected! -> ToDo: Impl. function to secure the vehicle!");}},
            Err(TryRecvError::Empty) => {},
            Err(TryRecvError::Disconnected) => {break;}
        }
        rclrs::spin_once(&node, 5).ok();
        thread::sleep(std::time::Duration::from_secs_f32(SAMPLINGTIME));
    }
    Ok(())
}
