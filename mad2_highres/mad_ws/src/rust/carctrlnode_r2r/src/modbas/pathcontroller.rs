pub mod pathcontroller{
   
  use std::f32;
  use crate::modbas::carparameters::CarParameters;
  use crate::modbas::spline::spline::Spline;

  /// Pathcontroller containing constant parameters and dynamic states
  pub struct PathController{
      tw: f32,              // closed-loop time constant [ s ]: 300e-3F   // warning because in the current version tw never gets used
      ky: f32,              // car length / (tw*tw)
      kpsi: f32,            // 2.0 * car length / tw
      tt: f32,              // lookahead time [ s ]: 100e-3F  
      pub wx: f32,          // reference arc length
      pub ws: Vec<f32>,     // reference point
      pub wpsi: f32,        // reference yaw angle
      pub wkappa: f32,      // reference curvature
      deltanmax: f32,       // max control signal for steering: 1.0F
      deltanmin: f32,       // min control signal for steering: -1.0F
      initialized: bool,    // state of Pathcontroller struct
      
  }
  /// Implementation of structure PathController
  impl PathController{

    /// constructor of PathController
    pub fn new(tw: f32, ky: f32, kpsi: f32, tt: f32) -> Self { 
      Self { tw, ky, kpsi, tt, wx: 0.0_f32, ws: vec![0.0_f32; 2], wpsi: 0.0_f32, wkappa: 0.0_f32, deltanmax: 1.0, deltanmin: -1.0, initialized: false,} 
    }

    /// Initialising spline, spline coefficients, carparameters and pathcontroller structs
    pub fn init(x: Vec<f32>, s1: Vec<f32>, s2:Vec<f32>, segments: Vec<u32>) -> (Spline, Vec<Vec<Vec<f32>>>, CarParameters, PathController){  

      let mut spline = crate::modbas::spline::spline::Spline::new(x, s1, s2, segments);                              // initialising spline
      let coefs = crate::modbas::spline::spline::Spline::computeCoefficients(&mut spline);                           // calculating spline coefficients 
      let carparameters = crate::modbas::carparameters::CarParameters::new();                                        // initialising carparameters 
      let mut pathcontroller = PathController::new(0.3, carparameters.l / 0.09, 2.0 * carparameters.l / 0.3, 0.1);   // initialising pathcontroller
      pathcontroller.initialized = true;                                                                             // set pathcontroller initialized

      return (spline, coefs, carparameters, pathcontroller)
    }

    /// Calculating one step of steering manipulation signal  
    pub fn step(&mut self, coefs: Vec<Vec<Vec<f32>>>, spline: &mut Spline, carparameters: &CarParameters, s1: f32, s2: f32, psi: f32, v: f32) -> f32 {
        
      let s = vec![s1, s2];
      let mut deltan = 0.0_f32;
        
      if self.initialized == true {
        self.step_reference(coefs, spline, &s, &v, carparameters);
        let mut delta = self.step_feedback(&s, &psi, &v, carparameters);
            
        delta += self.step_feedforward(carparameters);
        deltan = delta / carparameters.delta_max;
          
        if deltan > self.deltanmax {
          deltan = self.deltanmax;
        } else if deltan < self.deltanmin {
          deltan = self.deltanmin;
        }
      }
        return deltan;
    }
  
    /// Calculating reference point on spline 
    pub fn step_reference(&mut self, coefs: Vec<Vec<Vec<f32>>>, spline: &mut Spline, s: &Vec<f32>, v: &f32, carparameters: &CarParameters){
        
      let (imin1, x, dist) = spline.getNearest(&coefs, s, self.wx);
      let (ws, wsd, _wsdd) = spline.interpolate(&coefs, x, imin1);

      self.wpsi = wsd[1].atan2(wsd[0]);
      self.ws = ws;

      let mut wxlookahead = x + v * self.tt;

      if spline.periodic == true {
        let last = spline.breaks[spline.breaks.len() - 1];
        if wxlookahead > last {
          wxlookahead -= last;
        } else if wxlookahead < 0.0_f32 {
          wxlookahead += last;
        }
      }
       
      let (_ws2, wsd2, wsdd2) = spline.interpolate(&coefs, wxlookahead, usize::MAX);
      self.wkappa = (wsdd2[0] * wsdd2[0] + wsdd2[1] * wsdd2[1]).sqrt();
      let binormal = wsd2[0] * wsdd2[1] - wsdd2[0] * wsd2[1];

      if binormal < 0.0_f32 {
        self.wkappa = -self.wkappa;
      }
        
      if dist > 4.0_f32 * carparameters.l {
        self.wpsi = (self.ws[1] - s[1]).atan2(self.ws[0] - s[0]);
        self.wkappa = 0.0_f32;
      }
    }
  
    /// Calculating steering angle for next point 
    pub fn step_feedback(&mut self, s: &Vec<f32>, psi: &f32, v: &f32, carparameters: &CarParameters) -> f32{

      let ye =  (s[1] - self.ws[1]) * self.wpsi.cos() - (s[0] - self.ws[0]) * self.wpsi.sin();
      let psie = PathController::normalizerad(carparameters, psi - self.wpsi);
      let delta;
      let mut v1 = v.clone();

      if v1 >= 0.0_f32 && v1 < carparameters.speed_min {
        v1 = carparameters.speed_min;
      } else if v1 < 0.0_f32 && v1 > -carparameters.speed_min {
        v1 = -carparameters.speed_min;
      }

      delta = -(self.ky / v1 * ye + self.kpsi * psie) / v1;
  
      return delta;
    }

    /// Calculating steering angle for curvature
    pub fn step_feedforward(&mut self, carparameters: &CarParameters)-> f32{
        return (carparameters.l * self.wkappa).atan();
    }
    
    /// Convert radiant into circular
    pub fn normalizerad(carparameters: &CarParameters, rad:f32) -> f32{
        return rad - 2.0_f32 * carparameters.pi * (rad / (2.0_f32 * carparameters.pi) + 0.5_f32).floor();
    }
  }
}

  
  
  