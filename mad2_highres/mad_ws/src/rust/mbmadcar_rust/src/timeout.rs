use std::time::Duration;
use std::thread;

pub struct TimeOutParam {
    timer_limit:u32,  // timeout threshold
    err_timer: u32,   // error timer
    rcv_limit: u32,   // recover threshold after error
    rcv_cnt: u32,     // recover timer
    inc: u32,         // timer increments
    pub err: bool     // timeout detection
}

pub trait TimeOutDetection {
    fn new() -> Self;
    fn tick (&mut self);
    fn reset(&mut self);
    fn check_timeout(&mut self);
    fn check_recovery(&mut self);
}

impl TimeOutDetection for TimeOutParam {
    fn new() -> Self {
        Self { timer_limit: 50, err_timer: 0, rcv_limit: 50, rcv_cnt: 0, inc: 1, err: false}
    }

    fn tick(&mut self){
        if !self.err{
            self.err_timer = self.err_timer + self.inc;
            self.check_timeout();
        }
        thread::sleep(Duration::from_millis(self.inc.into()));
    }

    fn reset(&mut self){
        if self.err{
            self.rcv_cnt = self.rcv_cnt + 1;
            println!("Message received for recovery: {}",self.rcv_cnt);
            self.check_recovery();
        }
        self.err_timer = 0;
    }

    fn check_timeout(&mut self){
        if self.err_timer >= self.timer_limit{self.err = true;self.err_timer = 0;} 
    }

    fn check_recovery(&mut self){
        if self.rcv_cnt >= self.rcv_limit{self.err = false;self.rcv_cnt = 0;}
    }
}