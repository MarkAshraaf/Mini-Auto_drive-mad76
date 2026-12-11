function mbc_trackpi_waypoints2yaml(points, name, file)
%%
%% MAD76
%%
%% generates YAML for waypoints
%%
%% Copyright (C) 2017-2025, Frank Traenkle
%%
%% frank.traenkle@hs-heilbronn.6de, Hochschule Heilbronn, Germany
%%

fid = fopen(file, 'w'); % Open the file for writing
for i=1:2
    fprintf(fid, '    %s%d:\n', name, i); % individual coordinate
    for j = 1:length(points)
        fprintf(fid, '    - %.4f\n', points(i, j));
    end
end
fclose(fid); % Close the file

