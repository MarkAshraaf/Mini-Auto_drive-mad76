/// Module that implements a time based watchdog supervision
pub mod watchdog{
 
    use std::sync::mpsc::{self, Sender, Receiver};
    use std::thread;
    use std::time::{Duration};
    use std::process::Command;
    use std::os::unix::process::CommandExt;

    /// Watchdog structure
    pub struct Watchdog{
	    watchdog_time: u64 // Watchdog wait time [ µs ]
    }

    /// Implementation of structure PathController
    impl Watchdog{

        /// Initialises watchdog struct
        pub fn build_watchdog(watchdog_time: u64,) -> Watchdog {
            Watchdog{watchdog_time: watchdog_time}
        }
    
        /// Initialises watchdog struct and needed channel for return message to supervision
        pub fn initialize_watchdog(watchdog_time: u64)->(Sender<String>, Receiver<String>, Watchdog){
        
            let watchdog = Watchdog::build_watchdog(watchdog_time); // initialises watchdog struct

            let (tx, rx) = mpsc::channel();                         // initialises return channel for supervision
            
            return (tx, rx, watchdog)
        }
    
        // Starts the watchdog supervision
        pub fn start_watchdog(self, rx: mpsc::Receiver<String>) -> bool {

            
            let join_handle = thread::spawn(move||  {                           // creation of a new thread, to not block the code execution

                thread::sleep(Duration::from_micros(self.watchdog_time));       // locking thread for the predetermined time watchdog time
                    
                    let result = match rx.try_recv() {                          // checking if a message was received on the channel
                        
                        Ok(msg) => {                                            // if message was received
                                if msg=="processed"{                            // check if the message was the expected return message
                                    
                                }
                                else{
                                    panic!("Uncommon error");                   // panic! if a different message was received (case should not happen)
                                }
                                true                                            // return true to not trigger the watchdog
                        }
                        Err(_e) => {                                            // if no message was received 
                            println!("Watchdog: Time exceeded");                // terminal message that watchdog triggered
                            false                                               // return false to trigger watchdog
                        }
                        
            };

            result
            });

            let result = join_handle.join().unwrap();                           // wait for thread to finish and unwrap result

        return result                                                           
        }
        

        /// Returns message that code execution is finished to watchdog
        pub fn check_watchdog(tx: mpsc::Sender<String>){
            tx.clone().send(format!("processed")).unwrap();                     // sends message processed on channel
        }

        /// Restarts current process
        pub fn restart_process(){
            Command::new("/proc/self/exe").exec();                              // restarts current executable
        }

}
}

#[allow(dead_code)] // needed that the unused functions won't create a warning

/// Module that implements a time based checkpoint supervision
pub mod checkpoint{
    
    use std::time::{Instant};

    /// Checkpoint struct 
    pub struct Checkpoint{
        checkpointnumber: usize, // checkpoint number in chronologically order
        time: Instant,           // time stamp when checkpoint was set
        pub health: bool,        // health state of previous interval
    }

    
    /// Implementation of structure Checkpoint
    impl Checkpoint{
        
        /// Constructor of checkpoint struct
        pub fn build_checkpoint(checkpointnumber: usize, time: Instant, health: bool) -> Checkpoint {
            Checkpoint{
                checkpointnumber: checkpointnumber,
                time: time, 
                health: health, 
            }
        }

        /// Sets the first checkpoint and returns vector for storing checkpoints 
        pub fn start_checkpoint() -> Vec<Checkpoint> {

            let now = Instant::now();                                       // system time stamp
            let checkpoint = Checkpoint::build_checkpoint(0, now, true);    // initialising checkpoint struct with time stamp
            let checkpoints = vec!{checkpoint};                             // initialising vector for checkpoint structs

            checkpoints
        }

        /// Sets checkpoint struct 
        pub fn checkpoint(checkpoints: &mut Vec<Checkpoint>){

            let now = Instant::now();                                                       // system time stamp
            let checkpoint = Checkpoint::build_checkpoint(checkpoints.len(), now, true);    // initialising checkpoint struct with time stamp
            checkpoints.push(checkpoint);                                                   // pushing checkpoint struct into vector
        }

        /// Check if intervals met expected runtime
        pub fn checkpoint_supervision(checkpoints: &mut Vec<Checkpoint>, deadlines: &Vec<u128>) -> bool {

            let mut result = true;                                                                          // default result true

            for i in 0..checkpoints.len()-1{
                let timing = ((checkpoints[i+1].time).duration_since(checkpoints[i].time)).as_millis();     // calculate time span of intervals
                
                if timing > deadlines[i]{                                                                   // if time span is longer then expected, set interval health and result false   
                    checkpoints[i+1].health = false;
                    result = false; 
                }
            }
            result
        }

        
    }
}
#[allow(dead_code)] // needed that the unused functions won't create a warning

/// Module that implements a time based watchdog supervision with an additional smaller second time span, to set a health status
pub mod watchdog_health{

    use std::sync::mpsc::{self, Sender, Receiver};
    use std::thread;
    use std::time::{Duration, Instant};

    /// Constructor for struct Watchdoghealth
    pub struct Watchdoghealth{
        watchdog_time: u64,   // watchdog wait time [ µs ]
        io_time: u64,         // max runtime for health state true [ µs ]
        pub health: bool,     // health state of the monitored section
        pub runtime: u128,    // time the monitored section needed to be finished [ µs ]
    }   
    /// Implementation of structure Watchdoghealth
    impl Watchdoghealth{

        /// Constructor for struct watchdoghealth
        pub fn new(
            watchdog_time: u64,
            io_time: u64,
            health: bool,
            runtime: u128,) -> Watchdoghealth {
                Watchdoghealth{
                watchdog_time: watchdog_time,
                io_time: io_time,
                health: health,
                runtime: runtime,
            }
        }

        /// Initialises watchdoghealth struct and needed channels for return message to supervision and time stamp
        pub fn initialize_watchdoghealth(watchdog_time: u64, io_time: u64, health: bool, runtime: u128)->(Sender<String>, Receiver<String>, Sender<Instant>, Receiver<Instant>, Watchdoghealth){
            
            let watchdog = Watchdoghealth::new(watchdog_time, io_time, health, runtime); // initialise struct
            
            let (tx, rx) = mpsc::channel();                                              // initialise channel for return message
            let (txtime, rxtime) = mpsc::channel();                                      // initialise channel for time stamp

            return (tx, rx, txtime, rxtime, watchdog)
        }

        /// Starts monitoring of the code section
        pub fn start_watchdoghealth(&mut self,rx: mpsc::Receiver<String>, rxtime: mpsc::Receiver<Instant>) -> bool{
            
            let now = Instant::now();                                                       // time stamp for the start of the monitoring
            
            let watchdogtime = self.watchdog_time;                                          // fix for lifetime problem in thread

            let (txinternal, rxinternal) = mpsc::channel();                                 // channel to send result from watchdog thread or health thread
            let txinternalclone = txinternal.clone();                                       // clone sender to send from two threads to one receiver

            
            let join_handle = thread::spawn(move||  {                                       // spawn thread for watchdog monitoring

                thread::sleep(Duration::from_micros(watchdogtime));                         // thread blocks for the predetermined time

                    let result = match rx.try_recv() {                                      // checking if a message was received on the channel
                    
                        Ok(msg) => {                                                        // if message was received
                                if msg=="processed"{                                        // check if the message was the expected return message

                                }
                                else{
                                    panic!("uncommon error");                               // panic! if a different message was received (case should not happen)
                                }
                                true                                                        // return true to not trigger the watchdog
                        }
                        Err(_e) => {                                                        // if no message was received
                            txinternal.clone().send(format!("notprocessed")).unwrap();      // terminal message that watchdog triggered
                            false                                                           // return false to trigger watchdog
                        }
                    };
                result
            });

            let join_handle2 = thread::spawn(move||  {                                      // create second thread for early receive to stop watchdog supervision
            
                let new_now = rxtime.recv().unwrap();                                       // wait until message was received 
                txinternalclone.clone().send(format!("processed")).unwrap();                // send message to main thread that supervision ended
            
                new_now
            });

            let result;
            let message = rxinternal.recv().unwrap();                                       // wait for received messages from the two supervision threads

            if message == "processed"{                                                      // if the second thread send the first message
                let new_now = join_handle2.join().unwrap();                                 // get time stamp received from second thread
                let timing = (new_now.duration_since(now)).as_micros();                     // calculate runtime needed from the monitored operation
                
                if timing < self.io_time.into(){                                            // when the needed time was smaller then health status limit
                    self.health = true;                                                     // set health to true
                }
                
                self.runtime = timing;                                                      // set needed time of the monitored operation in struct
                result = true ;                                                             // return that watchdog was not triggered
            }
            else{
                result = join_handle.join().unwrap();                                       // return that watchdog was triggered
            }
        
        return result
        }

        /// Returns that operation has ended to supervision
        pub fn check_watchdoghealth(tx: mpsc::Sender<String>, txtime: mpsc::Sender<Instant>){

            tx.clone().send(format!("processed")).unwrap(); // send that monitored operation has finished (needed if return is close to watchdog trigger)                             
            let new_now = Instant::now();                   // set time stamp
            txtime.send(new_now).unwrap();                  // send time stamp to supervision
        }
    }
}


/// Unit-tests to test all 3 safety modules
#[cfg(test)]
mod tests {

    use super::*;
    use std::sync::mpsc::{self};
    use std::thread;
    use std::time::{Duration};
    
    /* 3-Tests to test module Watchdog 
    1.Test: Test io case, time gets not exceeded and watchdog should not trigger
    2.Test: Test nio case, time gets exceeded and watchdog should trigger
    3.Test: Test deadlock case, the code runs into deadlock and watchdog should trigger
    */

    #[test]
    fn test_io_watchdog() {
        let (testchannel, testreceiver) = mpsc::channel();                       // Channel to send result of watchdog to main thread for comparison with expected result
        let _handle = thread::spawn(||{                                          // spawn second thread for parallel testing (to be able to test deadlock)

        let (tx, rx, watchdog) = watchdog::Watchdog::initialize_watchdog(40000); // initialize watchdog

        let _handle = thread::spawn(move||{                                      // spawn third thread for parallel supervision

            let result = watchdog.start_watchdog(rx);                            // start watchdog supervision
            testchannel.clone().send(result).unwrap();                           // send watchdog result   
        });
       
        thread::sleep(Duration::from_micros(20000));                             // simulate runtime
       
        watchdog::Watchdog::check_watchdog(tx);                                  // send message to supervision that operation finished
        });
        let result = testreceiver.recv().unwrap();                               // wait for supervision result message from third thread
       
        assert_eq!(result, true);                                                // compare result with, expected result of testcase
    }

    #[test]
    fn test_nio_watchdog() {
        let (testchannel, testreceiver) = mpsc::channel();
        let _handle = thread::spawn(||{

        let (tx, rx, watchdog) = watchdog::Watchdog::initialize_watchdog(40000);

        let _handle = thread::spawn(move||{

            let result = watchdog.start_watchdog(rx);
            testchannel.clone().send(result).unwrap(); 
        });
       
        thread::sleep(Duration::from_micros(60000));

        watchdog::Watchdog::check_watchdog(tx);
        });
        let result = testreceiver.recv().unwrap();
       
        assert_eq!(result, false);   
    }

    #[test]
    fn test_deadlock_watchdog() {
        let (testchannel, testreceiver) = mpsc::channel();
        let _handle = thread::spawn(||{

        let (tx, rx, watchdog) = watchdog::Watchdog::initialize_watchdog(40000);

        let _handle = thread::spawn(move||{

            let result = watchdog.start_watchdog(rx);
            testchannel.clone().send(result).unwrap();
        });
       
        // simulate deadlock
        let n = 100;
        while n > 1 {       
           
        }

        watchdog::Watchdog::check_watchdog(tx);
        });
        let result = testreceiver.recv().unwrap();
       
        assert_eq!(result, false);
    }

    /* 4-Tests to test module Watchdoghealth 
    1.Test: Test io case, time gets not exceeded and the Watchdog should not trigger. Health should be true.
    2.Test: Test bad health status, only the smaller timespan for health status gets exceeded and watchdog should not trigger. Health should be false.
    3.Test: Test nio case, both timespans get exceeded and the Watchdog should trigger. Health should be false.
    4.Test: Test deadlock case, the code runs into deadlock and the Watchdog should trigger. Health should be false.
    */
    #[test]
    fn test_io_watchdoghealth() {
        let (testchannel, testreceiver) = mpsc::channel();                  // Channels to send result of watchdog to main thread for comparison with expected result
        let (testchannel2, testreceiver2) = mpsc::channel();
        let _handle= thread::spawn(||{                                      // spawn second thread for parallel testing (to be able to test deadlock)

        let (tx, rx, txtime, rxtime, mut watchdog) = watchdog_health::Watchdoghealth::initialize_watchdoghealth(40000, 20000, false, 0);

        let _handle = thread::spawn(move||{                                 // spawn third thread for parallel supervision

            let result = watchdog.start_watchdoghealth(rx, rxtime);         // start watchdog supervision
            testchannel.clone().send(result).unwrap();                      // send watchdog result 
            testchannel2.clone().send(watchdog.health).unwrap();            // send watchdog health status
        });

        thread::sleep(Duration::from_micros(10000));                        // simulate runtime
       
        watchdog_health::Watchdoghealth::check_watchdoghealth(tx, txtime);  // send message to supervision that operation finished
        });
        let result = testreceiver.recv().unwrap();                          // wait for supervision result message from third thread
        let health = testreceiver2.recv().unwrap();                         // wait for supervision health message from third thread

        assert_eq!(result, true);                                           // compare result with, expected result of testcase
        assert_eq!(health, true);                                           // compare health with, expected result of testcase
    }
      
    #[test]
    fn test_nio_healthio_watchdoghealth() {
        let (testchannel, testreceiver) = mpsc::channel();
        let (testchannel2, testreceiver2) = mpsc::channel();
        let _handle = thread::spawn(||{

        let (tx, rx, txtime, rxtime, mut watchdog) = watchdog_health::Watchdoghealth::initialize_watchdoghealth(40000, 20000, false, 0);

        let _handle= thread::spawn(move||{

            let result = watchdog.start_watchdoghealth(rx, rxtime);
            testchannel.clone().send(result).unwrap();
            testchannel2.clone().send(watchdog.health).unwrap();
        });

        thread::sleep(Duration::from_micros(30000));

        watchdog_health::Watchdoghealth::check_watchdoghealth(tx,txtime);
        });
        let result = testreceiver.recv().unwrap();
        let health = testreceiver2.recv().unwrap();

        assert_eq!(result, true);
        assert_eq!(health, false);  
    }

    #[test]
    fn test_nio_healthnio_watchdoghealth() {
        let (testchannel, testreceiver) = mpsc::channel();
        let (testchannel2, testreceiver2) = mpsc::channel();
        let _handle = thread::spawn(||{

        let (tx, rx, txtime, rxtime, mut watchdog) = watchdog_health::Watchdoghealth::initialize_watchdoghealth(40000, 20000, false, 0);

        let _handle = thread::spawn(move||{

            let result = watchdog.start_watchdoghealth(rx,rxtime);
            testchannel.clone().send(result).unwrap();
            testchannel2.clone().send(watchdog.health).unwrap();      
        });

        thread::sleep(Duration::from_micros(50000));

        watchdog_health::Watchdoghealth::check_watchdoghealth(tx,txtime);
        });
        let result = testreceiver.recv().unwrap();
        let health = testreceiver2.recv().unwrap();

        assert_eq!(result, false);
        assert_eq!(health, false);   
    }

    #[test]
    fn test_deadlock_watchdoghealth() {
        let (testchannel, testreceiver) = mpsc::channel();
        let (testchannel2, testreceiver2) = mpsc::channel();
        let _handle = thread::spawn(||{

        let (tx, rx, txtime, rxtime, mut watchdog) = watchdog_health::Watchdoghealth::initialize_watchdoghealth(40000, 20000, false, 0);

        let _handle = thread::spawn(move||{

            let result = watchdog.start_watchdoghealth(rx, rxtime);
            testchannel.clone().send(result).unwrap();
            testchannel2.clone().send(watchdog.health).unwrap();
        });

        // simulate deadlock
        let n=100;
        while n > 1 {
            
        }

        watchdog_health::Watchdoghealth::check_watchdoghealth(tx,txtime);
        });
        let result = testreceiver.recv().unwrap();
        let health = testreceiver2.recv().unwrap();
 
        assert_eq!(result, false);
        assert_eq!(health, false);  
    }


    /* 2-Tests to test module Checkpoint
    1.Test: Test io case, time gets not exceeded in any interval and result of the supervision should be true.
    2.Test: Test the second interval needs longer then expected, result should be false and the health status of the second interval should also be false.
    */
    #[test]
    fn test_checkpointio() {
        let deadlines = vec!{40, 40};                                                                   // expected runtimes of the two test intervals
        let mut checkpoints = checkpoint::Checkpoint::start_checkpoint();                               // first checkpoint
        thread::sleep(Duration::from_millis(20));                                                       // simulate runtime of the first interval
        checkpoint::Checkpoint::checkpoint(&mut checkpoints);                                           // second checkpoint
        thread::sleep(Duration::from_millis(20));                                                       // simulate runtime of the second interval
        checkpoint::Checkpoint::checkpoint(&mut checkpoints);                                           // third checkpoint
                                                                              
        let result = checkpoint::Checkpoint::checkpoint_supervision(&mut checkpoints, &deadlines);      // check if an interval exceeded expected time and set health status

        assert_eq!(result,true);                                                                        // compare to the expected result
        assert_eq!(checkpoints[1].health,true);                                                         // compare to the expected health
        assert_eq!(checkpoints[2].health,true);                                                         // compare to the expected health
    }

    #[test]
    fn test_checkpointnio() {
        let deadlines = vec!{40,40};
        let mut checkpoints = checkpoint::Checkpoint::start_checkpoint();
        thread::sleep(Duration::from_millis(20));
        checkpoint::Checkpoint::checkpoint(&mut checkpoints);
        thread::sleep(Duration::from_millis(60));
        checkpoint::Checkpoint::checkpoint(&mut checkpoints);

        let result = checkpoint::Checkpoint::checkpoint_supervision(&mut checkpoints, &deadlines);

        assert_eq!(result,false);
        assert_eq!(checkpoints[1].health,true);
        assert_eq!(checkpoints[2].health,false);
    }
}