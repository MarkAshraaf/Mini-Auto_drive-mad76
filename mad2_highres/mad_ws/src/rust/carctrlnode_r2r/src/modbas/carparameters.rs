/// Struct for Carparameters
pub struct CarParameters{ 
  pub l: f32,         // car length [m]: 99e-3F
  pub delta_max: f32, // max steering angle: 21.58deg -> 0.33898rad
  pub pi: f32,        // Constant PI
  pub speed_min: f32, // min car speed: 0.15F
}

/// Initialising Carparameters struct
impl CarParameters { 
  pub fn new() -> Self { 
     Self {l: 0.099_f32, delta_max: (0.33898_f32), pi: 3.14159274, speed_min: 0.15_f32,} // instantiates struct
  }
}