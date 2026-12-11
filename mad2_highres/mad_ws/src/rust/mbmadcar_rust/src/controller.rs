pub struct SpeedControllerParam {
    ts:f32,   //sampling time [ s ]
    ti:f32,   //integral time [ s ]
    kp:f32,   //gain
    umax:f32, //maximum manipulation signal
    umin:f32, //minimum manipulation signal
    sat:bool, //saturation
    ui:f32    //integral part
}

pub trait SpeedController {
    fn new(ts: f32) -> Self;
    fn step(&mut self, vref:f32,v:f32) -> f32;
}

impl SpeedController for SpeedControllerParam {
    fn new(ts: f32) -> Self {
        Self { ts: ts, ti: 0.247, kp: 0.344, umax: 1.0, umin: -1.0, sat: false, ui: 0.0 }
    }

    fn step(&mut self,vref: f32, v: f32) -> f32 {
        let mut u: f32 = 0.0; // manipulation signal
        let e = vref - v;    // control deviation
        if !self.sat{
            self.ui += self.ts / self.ti * e;
        };
        u = self.kp * (e + self.ui);
        if u > self.umax {
            u = self.umax;
            self.sat = true;
        } else if u<self.umin {
            u = self.umin;
            self.sat = true;
        } else {
            self.sat = false;
        };
        return u;
    }
}