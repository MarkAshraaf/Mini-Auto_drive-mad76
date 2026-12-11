#!/bin/bash

# zip files for lecture


dir=matlab/vertical2/mbc
files="$dir/mbc_binsearch.m \
$dir/mbc_car_display.m \
$dir/mbc_cmp_eps.m \
$dir/mbc_cmp.m \
$dir/mbc_config.m \
$dir/mbc_ppval.m \
$dir/mbc_spline_create.m \
$dir/mbc_spline_get_nearest.m \
$dir/mbc_spline_get_reference.m \
$dir/mbc_trackpi_create.m \
$dir/mbc_trackpi_display.m \
$dir/mbc_trackpi_spline.m \
$dir/mbc_track_get_cnt.m"

dir=matlab/vertical2/vertical
files="$files $dir/d71_data.m \
$dir/i01_data.m \
$dir/t71_mad76_small.m \
$dir/t71_mad76_params.mat \
$dir/VARIANT_COM_TYPE.m \
$dir/VARIANT_TYPE.m \
$dir/s06_sig_template.slx \
$dir/s06_data.m"
#$dir/s07_sig_template.slx \
#$dir/s07_data.m"


zip mad76 $files

exit 0

