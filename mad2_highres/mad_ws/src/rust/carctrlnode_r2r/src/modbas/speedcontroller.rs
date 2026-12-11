use num_traits::{Zero, Float}; // float trait for f32 and f64 generics

/// PID controller containing constant parameters and dynamic states
pub struct SpeedController<T: Float> { // generic structure
    ts: T,     // const sampling time [ s ]
    ti: T,     // const integral time [ s ]
    td: T,     // const derivative time [ s ]
    td1: T,    // const time constant DT1 [ s ]
    kp: T,     // const gain
    umin: T,   // const minimum manipulation signal
    umax: T,   // const maximum manipulation signal
    sat: bool, // state saturation
    ui: T,     // state integral part
    ud: T,     // state derivative part
    em1: T     // state control deviation of previous step
}

/// Implementation of generic structure SpeedController
impl<T: Float> SpeedController<T> { // T fulfills trait Float
    /// constructor of PidController
    pub fn new(ts: T, ti: T, td: T, td1: T, kp: T, umin: T, umax: T) -> Self { // returns Self type
         Self { ts, ti, td, td1, kp, umin, umax, sat: false, ui: Zero::zero(), ud: Zero::zero(), em1: Zero::zero() } // instantiates struct
    }

    /// execute one sampling step
    pub fn step(&mut self, vref: T, v: T) -> T {
        let e = vref - v; // control deviation
        if !self.sat { // anti-windup
            self.ui = self.ui + (self.ts * e / self.ti); // I part (backward differences)
        };
        self.ud = (self.td1 * self.ud + self.td * (e - self.em1)) / (self.td1 + self.ts); // DT1 part (backward differences)
        self.em1 = e; // delay deviation
        let mut u = self.kp * (e + self.ui); // manipulation signal
        if u > self.umax { // saturation
            u = self.umax;
            self.sat = true;
        } else if u < self.umin {
            u = self.umin;
            self.sat = true;
        } else {
            self.sat = false;
        };
        u // return manipulation signal
    }
    #[allow(dead_code)]
    /// reset PID states
    pub fn reset(&mut self) {
        self.ui = Zero::zero(); // generic set to zero using trait Zero
        self.ud = Zero::zero();
        self.em1 = Zero::zero();
        self.sat = false;
    }
}