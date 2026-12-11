#!/bin/bash

# zip files for lecture


dir=matlab/vertical2/mbc
files="$dir/mbc_carerror_display.m \
$dir/mbc_ekf_design.m \
$dir/mbc_ekf_design_discrete.m"

dir=matlab/vertical2/vertical
files="$files $dir/e6_data.m \
$dir/e6_nonlinsys_output.m \
$dir/e6_point_kappa.m \
$dir/e6bd_linsys.m \
$dir/e6bd_nonlinsys_f.m \
$dir/e6bd_nonlinsys_f.m \
$dir/e6bd_nonlinsys_h.m \
$dir/s08_sig_vehicledynamics_ekf.slx"


zip mad2ekf $files

exit 0

