#[allow(non_snake_case)]       // used to to be able to name the functions like in the c++ spline version

pub mod spline{

    /// Spline Struct    
    pub struct Spline{
        pub breaks: Vec<f32>, // spline breaks
        pub vals0: Vec<f32>,  // spline x-coordinates  
        pub vals1: Vec<f32>,  // spline y-coordinates
        segmentIds: Vec<u32>, // segmentIDs of the breaks  // warning because segmentIds are never used in the current version
        pub periodic: bool    // spline periodic or not  
    }

    impl Spline{
        
        /// Initialise new spline struct
        pub fn new(breaks: Vec<f32>, vals0: Vec<f32>, vals1: Vec<f32>, segmentIds: Vec<u32>) -> Spline {
            Spline{
                breaks: breaks,
                vals0: vals0,
                vals1: vals1,
                segmentIds: segmentIds,
                periodic: true,
            }
        }

        /// Compute spline coefficients
        pub fn computeCoefficients(&mut self) -> Vec<Vec<Vec<f32>>> {
            if self.periodic == true{
                let coefs = Spline::computeCoefficientsPeriodic(self);
                return coefs
            } else {
                let coefs = Spline::computeCoefficientsNatural(self);
                return coefs
            }
        }

        /// Computes spline coefficients for non periodic splines
        pub fn computeCoefficientsNatural(spline: &Spline) -> Vec<Vec<Vec<f32>>> {
            let n = spline.breaks.len(); 
            let dim = 2;
            let (x, mut a, mut b)=Spline::Tridiagonalsystem(dim+1, n);
            let mut vals = vec![vec![0.0f32; 2]; spline.vals0.len()];

            for i in 0..spline.vals0.len() {
                vals[i][0] =spline.vals0[i];
                vals[i][1] = spline.vals1[i];
            }  

            a[0][0] = 0.0_f32;
            a[0][1] = 1.0_f32;
            a[0][2] = 0.0_f32;
            a[n-1][0] = 0.0_f32;
            a[n-1][1] = 1.0_f32;
            a[n-1][2] = 0.0_f32;

            for j in 0..dim {
                b[0][j] = 0.0_f32;
                b[n-1][j] = 0.0_f32;
            }
       
            for i in 1..(n-1) {
                a[i][0] = (spline.breaks[i] - spline.breaks[i-1]) / 6.0_f32;
                a[i][1] = (spline.breaks[i+1] - spline.breaks[i-1]) / 3.0_f32;
                a[i][2] = (spline.breaks[i+1] - spline.breaks[i]) / 6.0_f32;
                for j in 0..dim{
                    b[i][j] = (vals[i+1][j] - vals[i][j]) / (spline.breaks[i+1] - spline.breaks[i])- (vals[i][j] - vals[i-1][j]) / (spline.breaks[i] - spline.breaks[i-1]);
                }
            }
        
            let vals2 = Spline::solve(a,b,x,dim);
            let mut coefs= vec![vec![vec![0.0f32; 4]; dim];n-1];

            for i in 0..(n-1){
                let h = spline.breaks[i+1] - spline.breaks[i];
                for j in 0..dim  {
                    coefs[i][j][3] = (-vals2[i][j] + vals2[i+1][j]) / (6.0_f32 * h);
                    coefs[i][j][2] = 0.5_f32 * vals2[i][j];
                    coefs[i][j][1] = (-vals[i][j] + vals[i+1][j]) / h - h * (2.0_f32 * vals2[i][j] + vals2[i+1][j]) / 6.0_f32;
                    coefs[i][j][0] = vals[i][j];
                }
            }
            
        return coefs
        }

        /// Computes spline coefficients for periodic splines
        pub fn computeCoefficientsPeriodic(spline: &Spline)-> Vec<Vec<Vec<f32>>> {
            let mut vals = vec![vec![0.0f32; 2]; spline.vals0.len()];

            for i in 0..spline.vals0.len() {
                vals[i][0] =spline.vals0[i];
                vals[i][1] = spline.vals1[i];  
            }  

            let n = spline.breaks.len() - 1; 
            let dim = 2;
        
            let help = vals[n].clone();
            vals[0] = help.to_vec(); 

        
            let (x, mut a, mut b) = Spline::Tridiagonalsystem(dim+1, n);
       
            a[0][0] = (spline.breaks[n] - spline.breaks[n-1]) / 6.0_f32;
            a[0][1] = (spline.breaks[1] - spline.breaks[0] + spline.breaks[n] - spline.breaks[n-1]) / 3.0_f32;
            a[0][2] = (spline.breaks[1] - spline.breaks[0]) / 6.0_f32;

            for j in 0..dim {
                b[0][j] = (vals[1][j] - vals[0][j]) / (spline.breaks[1] - spline.breaks[0]) - (vals[n][j] - vals[n-1][j]) / (spline.breaks[n] - spline.breaks[n-1]);
            }

            b[0][2] = 0.0_f32;

            for i in 1..n  {
                a[i][0] = (spline.breaks[i] - spline.breaks[i-1]) / 6.0_f32;
                a[i][1] = (spline.breaks[i+1] - spline.breaks[i-1]) / 3.0_f32;
                a[i][2] = (spline.breaks[i+1] - spline.breaks[i]) / 6.0_f32;
                for j in 0..dim {
                    b[i][j] = (vals[i+1][j] - vals[i][j]) / (spline.breaks[i+1] - spline.breaks[i])- (vals[i][j] - vals[i-1][j]) / (spline.breaks[i] - spline.breaks[i-1]);
                }
                b[i][2] = 0.0_f32;
            }

            let u = vec![-a[0][1], a[n-1][2]];
            let v = vec![1.0_f32,-a[0][0] / a[0][1]];
            b[0][2] = u[0];
            b[n-1][2] = u[1];
            a[0][0] = 0.0_f32;
            a[0][1] -= u[0] * v[0];
            a[n-1][1] -= u[1] * v[1];
            a[n-1][2] = 0.0_f32;

        
            let mut x = Spline::solve(a,b,x,dim+1);

            for j in 0..dim {
                let  a =(v[0]*x[0][j] + v[1]*x[n-1][j]) / (1.0_f32 + v[0]*x[0][2] + v[1]*x[n-1][2]) ;
                x[0][j] -= a * x[0][2];
                x[n-1][j] -= a * x[n-1][2];
            }

            let help2 = x[0].clone();
            x.push(help2);
        
            let mut coefs= vec![vec![vec![0.0_f32; 4]; dim];spline.breaks.len()-1];

            for i in 0..n{
                let h = spline.breaks[i+1] - spline.breaks[i];
                for j in 0..dim  {
                    coefs[i][j][3] = (-x[i][j] + x[i+1][j]) / (6.0_f32 * h);
                    coefs[i][j][2] = 0.5_f32 * x[i][j];
                    coefs[i][j][1] = (-vals[i][j] + vals[i+1][j]) / h - h * (2.0_f32 * x[i][j] + x[i+1][j]) / 6.0_f32;
                    coefs[i][j][0] = vals[i][j];
                }
            }
            
        return coefs;
        }
       
        /// Interpolate spline at specific arc length and calculate the two derivatives
        pub fn interpolate(&mut self, coefs: &Vec<Vec<Vec<f32>>>, mut x: f32,  pieceIdx: usize)-> (Vec<f32>, Vec<f32>, Vec<f32>){
            let dim = 2;
            let i;

            if self.periodic == true {
                x %= self.breaks[self.breaks.len()-1];
            }

            if pieceIdx < usize::MAX {
                i = pieceIdx;
            } else {
                i = Spline::binarySearch(x,&self);
            }

            let mut y=vec![0.0_f32;dim];
            let mut yd=vec![0.0_f32;dim];
            let mut ydd=vec![0.0_f32;dim];
        
            let dx = x - self.breaks[i];
            for j in 0..dim {
                y[j] = ((coefs[i][j][3] * dx + coefs[i][j][2]) * dx + coefs[i][j][1]) * dx + coefs[i][j][0];
                yd[j] = (3.0_f32 * coefs[i][j][3] * dx + 2.0_f32 * coefs[i][j][2]) * dx + coefs[i][j][1];
                ydd[j] = 6.0_f32 * coefs[i][j][3] * dx + 2.0_f32 * coefs[i][j][2];
            }

        return (y,yd,ydd);
        }

        /// Calculate nearest break point to a given point
        pub fn getNearestInternal(spline: &Spline,y: &Vec<f32>)-> usize {
            let mut dmin = f32::MAX;
            let mut imin1return = 0;

            for i in 0..spline.breaks.len() {
                let d = Spline::get_distance(&spline,y, i);
                if d < dmin {
                    dmin = d;
                    imin1return = i;
                }
            }

        return imin1return;
        }

        /// Get nearest point on spline
        pub fn getNearest(&mut self, coefs: &Vec<Vec<Vec<f32>>>, y: &Vec<f32>, x: f32)->(usize, f32, f32){
            let imin1 = 0;
            let mut dist = 0.0_f32;

            let mut vals = vec![vec![0.0f32; 2]; self.vals0.len()];
            
            for j in 0..self.vals0.len() {
                vals[j][0] = self.vals0[j];
                vals[j][1] = self.vals1[j]; 
            }  

            if self.breaks.len() >= 2 {
                let mut  imin1 = Spline::getNearestInternal(&self,&y);

                let iminnew = imin1.clone() as i32;
                let mut imin2 = 0;
                let mut iprev = 0;
                let mut iprevnew =iminnew - 1;
                let mut inext = imin1 + 1;
                let mut inextnew = iminnew +1;
                let length = self.breaks.len() as i32;

                if self.periodic == true {
                    if iprevnew < 0 {
                        iprevnew = length - 2;
                        iprev = self.breaks.len()-2;
                    }
                    if inextnew > length - 1 {
                        inext = 1;
                        inextnew=1;
                    }
                }
                
                if iprevnew < 0 || iprevnew >= length {
                    imin2 = inext;
                } else if inextnew >= length {
                    imin2 = imin1;
                    imin1 = iprev;
                } else if Spline::get_distance(&self,&y, iprev) < Spline::get_distance(&self,&y, inext) {
                    imin2 = imin1;
                    imin1 = iprev;
                } else {
                    imin2 = inext;
                }

                let y12 = vec![vals[imin2][0] - vals[imin1][0],vals[imin2][1] - vals[imin1][1] ];
                let y1 = vec![y[0] - vals[imin1][0],y[1] - vals[imin1][1]  ];
                let mut x12 = self.breaks[imin2] - self.breaks[imin1];

                let helplenbreaks = self.breaks.len();
        
                if self.periodic == true {
                    if x12 > self.breaks[helplenbreaks-1] {
                        x12 = x12 - self.breaks[helplenbreaks-1];
                    } else if x12 < 0.0_f32 {
                        x12 = x12 + self.breaks[helplenbreaks-1];
                    }
                }

                let mut dx = (y12[0] * y1[0] + y12[1] * y1[1]) * x12 / (y12[0] * y12[0] + y12[1] * y12[1]);

                if dx < 0.0_f32 {
                    dx = 0.0_f32;
                } else if dx > x12 {
                    dx = x12;
                }
                let xinit = self.breaks[imin1] + dx;

        
                let mut x = xinit; // first guess
                let itermax = 3;
                'outer: for _iter in 0..itermax{
                    
                    let (sv, sdv, sddv)=self.interpolate(&coefs, x, imin1);
                    // first derivative of distance
                    let dd = -2.0_f32 * ((y[0] - sv[0]) * sdv[0]
                        + (y[1] - sv[1]) * sdv[1]);
                    // second derivative of distance
                    let ddd = 2.0_f32 * (1.0_f32 - (y[0] - sv[0]) * sddv[0]
                        - (y[1]- sv[1]) * sddv[1]);

                    // epsilon error of ddd and delta
                    let eps = 1e-3_f32 ;
                    
                    if ddd.abs() < eps {
                        break 'outer;
                    }

                    let deltax = -dd / ddd;
                    x += deltax;

                    if deltax.abs() < eps {
                        break 'outer;
                    }

                }
                if x < self.breaks[imin1] || x > self.breaks[imin1] + x12 {
                    x = xinit;
                }

                // compute distance
                let (sv, _sdv, _sddv)= self.interpolate(&coefs,x,imin1);

                dist = ((y[0] - sv[0]) * (y[0] - sv[0]) + (y[1] - sv[1]) * (y[1] - sv[1])).sqrt();
                return (imin1,x,dist);
                } 
                else{
                    //else closure only for return type problems
                return (imin1,x,dist);
                }
        }

        /// Get the next break-point
        pub fn binarySearch(x: f32, spline: &Spline)-> usize {
            let mut imin = 0;
            let mut imax = spline.breaks.len() - 1;
            let mut i;
            while imin < imax - 1 {
                i = (imin + imax) / 2;
                if x >= spline.breaks[i] {
                    imin = i;
                } else if x < spline.breaks[i] {
                    imax = i;
                }   
            }
            
        return imin;
        }

        /// Initialises 3 matrices for coefs calculation
        pub fn Tridiagonalsystem(dim: usize, n: usize)-> (Vec<Vec<f32>>, Vec<Vec<f32>>, Vec<Vec<f32>>){
            let x = vec![vec![0.0f32; 3]; n];
            let a = vec![vec![0.0f32; dim]; n];
            let b = vec![vec![0.0f32; dim]; n];
        
            return (x,a,b);
        }
            
        /// Solves System
        pub fn solve(mut a: Vec<Vec<f32>>, mut b: Vec<Vec<f32>>, mut x: Vec<Vec<f32>>, dim: usize) -> Vec<Vec<f32>> {     
        let n = b.len();
        a[0][2] /= a[0][1];

        for j in 0..dim {
            b[0][j] /= a[0][1];
        }

        let mut div: f32;

        for i in 1..n {
            div = a[i][1] - a[i][0] * a[i-1][2];
            a[i][2] /= div;

            for j in 0..dim{
                b[i][j] = (b[i][j] - a[i][0] * b[i-1][j]) / div;
            }
        }

        for j in 0..dim {
            x[n-1][j] = b[n-1][j];
        }

        for i in (0..(n-1)).rev(){

            for j in 0..dim {
                x[i][j] = b[i][j] - a[i][2] * x[i+1][j];
            }
        }

        return x;
        }

        /// Calculates distance between two points
        pub fn get_distance(spline: &Spline,y: &Vec<f32>, i: usize)-> f32 {
            let mut vals = vec![vec![0.0f32; 2]; spline.vals0.len()];
            
            for j in 0..spline.vals0.len() {
                vals[j][0] = spline.vals0[j];
                vals[j][1] = spline.vals1[j];
            }  
            
            let yd= [y[0]-vals[i][0], y[1]-vals[i][1]];
            return (yd[0]*yd[0]+ yd[1]*yd[1]).sqrt();
        }

    }
}



