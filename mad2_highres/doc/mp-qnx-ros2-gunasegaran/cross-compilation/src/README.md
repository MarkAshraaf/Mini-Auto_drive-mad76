Do the following steps to create ros2-binaries for QNX:


''' terminal
cd ~/<ws_ros2_qnx>

mkdir -p src/qnx_deps

vcs import src/qnx_deps < qnx_deps.repos

cd ~/<ws_ros2_qnx>/src

./patch-pkgxml.py --path=src

./colcon-ignore.sh

export CPU=<CHOOSE ARCHITECTURE> // x86_64 or aarch64

. ~/qnx710/qnxsdp-env.sh

./build-ros2.sh
'''