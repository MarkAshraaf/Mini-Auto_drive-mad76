"""Script for copying MATLAB generated code to ROS2 package.

Run this script from root of this repository:

cd mad2/
python3 copy_codeexport.py
"""

import shutil
import pathlib
import os

# CHANGE HERE
MATLAB_WORK_DIRECTORY = "./matlab/madctrl"

matlab_path = pathlib.Path(MATLAB_WORK_DIRECTORY)
matlab_export_path = (matlab_path / "src") / "planner"

print("Code located in", matlab_export_path)

package_path = pathlib.Path("mad_ws/src/mbmadfrenetplanner")
package_src_path = package_path / "src"

# DELETES mbmadfrenetplanner/src folder
shutil.rmtree(str(package_src_path))

shutil.copytree(matlab_export_path / "src", package_src_path)
os.remove(package_path / "src/main.cpp") # deletes MATLAB generated main.cpp

matlab_export_include_path = matlab_export_path / "include/planner"
ros_planner_include_path = package_path / "include/planner"
shutil.rmtree(str(ros_planner_include_path))
shutil.copytree(matlab_export_include_path, ros_planner_include_path)

print("Done!\a")
