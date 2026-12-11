mod modbas; // use local module modbas

use futures::{ executor::LocalPool };
use std::time::{Instant};
use std::thread;
use std::sync::mpsc::{self};
use std::sync::{ Arc, Mutex };
use std::io;

fn main() -> Result<(), Box<dyn std::error::Error>> {                                                             // size of trait Error not known at compile time -> dynamical depatch and box its
    
        const CARID: u8 = 0;                                                                                      // id of car to be controlled
        const SAMPLINGTIME: f32 = 22e-3;                                                                          // sampling time of controller [ s ]

        let carctrlnode = Arc::new(Mutex::new(modbas::carctrlnode::CarCtrlNode::new(CARID, SAMPLINGTIME)?));      // initializing node struct 
        let mut pool = LocalPool::new();                                                                          // pool of futures
        let spawner = pool.spawner();                                                                             // spawner
        carctrlnode.lock().unwrap().run(spawner)?;                                                                // async run futures

        let (testchannel, testreceiver) = mpsc::channel();                                                        // channel to start test deadlock    
        
        // thread to receive start for deadlock test
        let _handle = thread::spawn(move||{
            loop{

                let mut fault = String::new();                                                                    
                let _terminalerror = io::stdin().read_line(&mut fault);                                           // receive terminal input
                testchannel.send(fault).unwrap();                                                                 // send message to start deadlock
                
            }
        });

        // start infinite loop
        loop {                                                                                                    
            
            // start runtime supervision
            let (tx, rx, watchdog) = modbas::safety::watchdog::Watchdog::initialize_watchdog(50000);              // initialize watchdog
            let _handle = thread::spawn(move||{
                let now = Instant::now();
                let deadlock = watchdog.start_watchdog(rx);                                                       // start watchdog

                if deadlock == false {
                    println!("watchdog needed{}", now.elapsed().as_micros());                                     // print time watchdog needed (for verification only)
                    modbas::safety::watchdog::Watchdog::restart_process();                                        // if watchdog detected runtime-fault, restart process
                }  
           });

            // deadlock simulation 
            let _result = match testreceiver.try_recv(){                                                          // if terminal input was received, start deadlock
                Ok(_msg) => {
                    while 1<2{

                    }
                    true
                }
                Err(_e) => {
                    false
                }
            };
            
            carctrlnode.lock().unwrap().spin_once();                                                              // activate ROS (process callbacks)
            pool.run_until_stalled();                                                                             // run futures that can make progress
            
            modbas::safety::watchdog::Watchdog::check_watchdog(tx);                                               // watchdog reset
        }
    }
   

