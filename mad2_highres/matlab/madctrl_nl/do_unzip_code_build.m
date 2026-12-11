% does not work -> unzip('d1.zip', '../../mad_ws/src/mbmadctrl/src/') -> still uses paths inside the zip
cur_path = pwd;

does_exist = false;
dir1 = '~/PERSISTENT/mad2/mad_ws/src/mbmadctrl/src/';
dir2 = '~/mad2/mad_ws/src/mbmadctrl/src/';

if(exist(dir1, 'dir') == 7)
    does_exist = true;
    cd(dir1);
end

if(exist(dir2, 'dir') == 7)
    does_exist = true;
    cd(dir2);
end

if(does_exist)
    system(['unzip -j ',cur_path,'/d1.zip'])
%     cd ..
%     cd ..
%     cd ..
%     system('colcon build --symlink-install')
    cd(cur_path)
end

