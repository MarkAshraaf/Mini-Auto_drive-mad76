#!/bin/bash


if [ "$#" -ne 1 ]; then
    echo "Usage: $0 <userid>"
    exit 1
fi

id=$1
id_dec=$((10#$id))  # ensure decimal interpretation
user="lab$id"
passwd="rtrules$id"
rosid=$((id_dec + 220))

# remove user if exists
if id "$user" &>/dev/null; then
    echo "Stopping VNC server for user $user ..."
    systemctl stop "tigervncserver@:$id_dec.service"
    echo "Removing existing user $user ..."
    userdel -rf "$user"
fi

# create user
echo "Creating user $user ..."
useradd -m -G users,mad -s /bin/bash "$user"
echo "$user:$passwd" | chpasswd

# set disk quota
setquota -a "$user" 8G 10G 0 0 / 

# set VNC passwd
echo "Configuring VNC for user $user ..."
vncdir="/home/$user/.vnc"
vncpasswd="$vncdir/passwd"
sudo -u "$user" mkdir -p "$vncdir"
echo $passwd | sudo -u "$user" vncpasswd -f > $vncpasswd
chown $user:$user $vncpasswd
chmod 600 $vncpasswd
systemctl enable "tigervncserver@:$id_dec.service"
systemctl start "tigervncserver@:$id_dec.service"

# configure .bashrc
echo "Extending .bashrc for user $user ..."
cat <<EOF >> "/home/$user/.bashrc"

export RMW_IMPLEMENTATION=rmw_fastrtps_cpp
export ROS_DOMAIN_ID=$rosid
source /opt/ros/jazzy/setup.bash
umask 077
EOF

# configure MAD76
#sudo -u "$user" bash <<EOF
#umask 077
#mkdir -p /home/$user/src
#cd /home/$user/src
#git clone https://github.com/modbas/mad76
#cd /home/$user/src/mad76/mad_ws
#matlab2025a -nosplash -nodesktop -r "pyenv /usr/bin/python3.10; ros2genmsg src; exit"
#EOF
