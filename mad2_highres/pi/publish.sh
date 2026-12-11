#!/usr/bin/env bash
# publish mad_ws and MATLAB to mad76 git repo

from=~/src/mad2
to=~/src/mad76

rsync -acv --ignore-times --existing --update $from/mad_ws/src/ $to/mad_ws/src
rsync -acv --ignore-times --existing --update $from/pi/madpi_ws/ $to/madpi_ws
rsync -acv --ignore-times --existing --update $from/matlab/vertical2/ $to/matlab

exit 0
