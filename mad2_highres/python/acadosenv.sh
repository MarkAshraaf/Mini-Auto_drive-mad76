#! /usr/bin/bash

. .acados/bin/activate
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:"$ACADOS_INSTALL_DIR/lib"
export ACADOS_SOURCE_DIR="$ACADOS_INSTALL_DIR"