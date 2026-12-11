use r2r;
use futures::{executor::{LocalSpawner}, StreamExt, task::LocalSpawnExt, future};
use std::sync::{ Arc, Mutex };
use super::speedcontroller::*;

/// Encapsulates ROS2 node
pub struct CarCtrlNode {
    carid: u8,          // car id 
    samplingtime: f32,  // samplingtime
    node: r2r::Node     // ROS2 node
}

/// Implementation of behavior
impl CarCtrlNode {
    /// Constructor
    pub fn new(carid: u8, samplingtime: f32) -> Result<Self, Box<dyn std::error::Error>> {   // size of trait Error not known at compile time -> dynamical depatch and box its                                                     
         
        let ctx = r2r::Context::create()?;                                                   // ? propagates Error Result to return
        let node = r2r::Node::create(ctx, "carctrlnode_r2r", "")?;                           // create node
        Ok(Self {                                                                            // return OK result embedding struct instance
            carid: carid,
            samplingtime: samplingtime,
            node: node            
        })
    }
    
    
    /// Spawn async futures
    pub fn run(&mut self, spawner: LocalSpawner) -> Result<(), Box<dyn std::error::Error>> {        
        let sub_caroutputs = self.node.subscribe::<r2r::mbmadmsgs::msg::CarOutputsExtList>("/mad/locate/caroutputsext")?;                        // create subscriber for caroutsputsext
        let pub_carinputs = self.node.create_publisher::<r2r::mbmadmsgs::msg::CarInputs>(format!("/mad/car{}/carinputs", self.carid).as_str())?; // create publisher for carinputs
       
        let vref = Arc::new(Mutex::<f32>::new(0.0));                // Atomically Reference Counter
        let vref_controller = Arc::clone(&vref);                    // clone of ARC (for CarOutputsExt callback)

        let s1ref = Arc::new(Mutex::new(Vec::new()));               // Atomically Reference Counter
        let s1ref_controller = Arc::clone(&s1ref);                  // clone of ARC (for CarOutputsExt callback)

        let s2ref = Arc::new(Mutex::new(Vec::new()));               // Atomically Reference Counter
        let s2ref_controller = Arc::clone(&s2ref);                  // clone of ARC (for CarOutputsExt callback)

        let breaksref = Arc::new(Mutex::new(Vec::new()));           // Atomically Reference Counter
        let breaksref_controller = Arc::clone(&breaksref);          // clone of ARC (for CarOutputsExt callback)

        let segmentsref = Arc::new(Mutex::new(Vec::new()));         // Atomically Reference Counter
        let segmentsref_controller = Arc::clone(&segmentsref);      // clone of ARC (for CarOutputsExt callback)

        let mut deltanormalized = 0.0;                              // variable for final steering signal
        let mut received = 0;                                       // variable needed to make sure maneuver received
        let carid = self.carid;                                     // clone carid to local variable --> self does not need to be moved to future

        let mut speedcontroller = SpeedController::new(self.samplingtime, 0.247, 0.0, 0.0, 0.344, -1.0, 1.0); // instantiate PID controller locally

        let msg_carinputs = r2r::mbmadmsgs::msg::CarInputs { // construct output message, sends pedals 0.0 for safety stop
            carid: carid,
            cpseq: r2r::mbsafemsgs::msg::CheckpointSequence { cpseq: vec! [], cur_cpid: 0, health: true },
            opmode: 0,
            cmd: 1,
            pedals: 0.0,
            steering: 0.0,
        };
        pub_carinputs.publish(&msg_carinputs).unwrap();     // publish safety stop


        //Spawns a task that polls the given future with output () to completion.
        spawner.spawn_local(async move {                                            // async closure where locals are moved
            sub_caroutputs.for_each(|msg| {                                         // async closure for each receive event in stream (waits for completion before next iteration step)
                
                for car in msg.list {                                               // loop over cars in car list
                    if car.carid == carid {                                         // pick ego car
                        
                        let vref = vref_controller.lock().unwrap();                 // lock mutex of ARC, unwrap PANICS on error
                        let u = speedcontroller.step(*vref, car.v);                 // dereference ARC and execute PID controller
                        
                        let breaksref = breaksref_controller.lock().unwrap();       // lock mutex of ARC, unwrap PANICS on error
                        let b = breaksref.to_vec();                                 // conversion into vector, for easier use in pathcontroller                      
                        
                        let segmentsref = segmentsref_controller.lock().unwrap();   // lock mutex of ARC, unwrap PANICS on error
                        let seg = segmentsref.to_vec();                             // conversion into vector, for easier use in pathcontroller 

                        let s1ref = s1ref_controller.lock().unwrap();               // lock mutex of ARC, unwrap PANICS on error
                        let s1 = s1ref.to_vec();                                    // conversion into vector, for easier use in pathcontroller 
                        
                        let s2ref = s2ref_controller.lock().unwrap();               // lock mutex of ARC, unwrap PANICS on error
                        let s2 = s2ref.to_vec();                                    // conversion into vector, for easier use in pathcontroller 
                                                                                  
                        if seg.len() > 1 {                                          // Check if message is not empty
                             received = 1;                                                              
                        }   
                        
                        if received == 1{                                           // if message is not empty start pathcontrolling
                            let (mut spline, coefs, carparameters, mut pathcontroller) = crate::modbas::pathcontroller::pathcontroller::PathController::init(b, s1, s2, seg); // Init Pathcontrolling
                    
                            deltanormalized = pathcontroller.step(coefs, &mut spline, &carparameters,  car.s[0], car.s[1], car.psi, *vref); // execute one pathcontrolling step
                        
                            let msg_carinputs = r2r::mbmadmsgs::msg::CarInputs {                                                            // construct output message
                                carid: car.carid,
                                cpseq: r2r::mbsafemsgs::msg::CheckpointSequence { cpseq: vec! [], cur_cpid: 0, health: true },
                                opmode: 0,
                                cmd: 1,
                                pedals: u,
                                steering: deltanormalized,
                            
                            };
                        
                            pub_carinputs.publish(&msg_carinputs).unwrap();                                                                 // publish output message
                        
                        } else {
                            let msg_carinputs = r2r::mbmadmsgs::msg::CarInputs {                                                            // construct output message with pedals 0.0 for empty received message
                                carid: car.carid,
                                cpseq: r2r::mbsafemsgs::msg::CheckpointSequence { cpseq: vec! [], cur_cpid: 0, health: true },
                                opmode: 0,
                                cmd: 1,
                                pedals: 0.0,
                                steering: 0.0,
                            };
                            pub_carinputs.publish(&msg_carinputs).unwrap();                                                                 // publish output message
                        }
                    }
                }
                future::ready(())                                                                                                           // return future which is immediately ready
            })
            .await                                                                                                                          // wait for future completion
        })?;

        let sub_maneuver = self.node.subscribe::<r2r::mbmadmsgs::msg::DriveManeuver>(format!("/mad/car{}/maneuver", self.carid).as_str())?; // subscribe maneuver message
        
        let vref_maneuver = Arc::clone(&vref);                                  // clone of ARC (for DriveManeuver callback)
        let segmentsref_maneuver = Arc::clone(&segmentsref);                    // clone of ARC (for DriveManeuver callback)
        let breaksref_maneuver = Arc::clone(&breaksref);                        // clone of ARC (for DriveManeuver callback)
        let s1ref_maneuver = Arc::clone(&s1ref);                                // clone of ARC (for DriveManeuver callback)
        let s2ref_maneuver = Arc::clone(&s2ref);                                // clone of ARC (for DriveManeuver callback)
       
        spawner.spawn_local(async move {
            sub_maneuver.for_each(|msg| {
                let mut vref = vref_maneuver.lock().unwrap();                   // lock mutex of ARC, unwrap PANICS on error
                *vref = msg.vmax;                                               // dereference ARC
                
                let mut breaksref = breaksref_maneuver.lock().unwrap();         // lock mutex of ARC, unwrap PANICS on error
                *breaksref = msg.breaks;                                        // dereference ARC

                let mut s1ref = s1ref_maneuver.lock().unwrap();                 // lock mutex of ARC, unwrap PANICS on error
                *s1ref = msg.s1;                                                // dereference ARC

                let mut s2ref = s2ref_maneuver.lock().unwrap();                 // lock mutex of ARC, unwrap PANICS on error
                *s2ref = msg.s2;                                                // dereference ARC

                let mut segmentsref = segmentsref_maneuver.lock().unwrap();     // lock mutex of ARC, unwrap PANICS on error
                *segmentsref = msg.segments;                                    // dereference ARC
                
                future::ready(())
            })
            .await
        })?;        
        Ok(()) // result = Ok
    }

    /// give control to ROS2
    pub fn spin_once(&mut self) {
        self.node.spin_once(std::time::Duration::from_secs_f32(1.0));        
    }

    #[allow(dead_code)]
    // function to stop car (not used)
    pub fn stop_driving(&mut self) -> Result<(), Box<dyn std::error::Error>> {

        let pub_carinputs = self.node.create_publisher::<r2r::mbmadmsgs::msg::CarInputs>(format!("/mad/car{}/carinputs", self.carid).as_str())?;  
        let carid = self.carid;
        let msg_carinputs = r2r::mbmadmsgs::msg::CarInputs { // construct output message
            carid: carid,
            cpseq: r2r::mbsafemsgs::msg::CheckpointSequence { cpseq: vec! [], cur_cpid: 0, health: true },
            opmode: 0,
            cmd: 0,
            pedals: 0.0,
            steering: 1.0
        };
        pub_carinputs.publish(&msg_carinputs).unwrap();     // publish output message
        Ok(())
    }
}
