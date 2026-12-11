% copies generated code of referenced models while ignoring CMakeLists.txt
function copy_codegen_models(models)

curDir = cd;

sourceFolderName = 'src';
sourceSubFolder = models;

arch = computer('arch');
if strcmp(arch, 'win64')
    separator = '\';
elseif strcmp(arch, 'glnxa64')
    separator = '/';
else 
    error([ arch ' is not supported' ]);
end

for j = 1:length(sourceSubFolder)
    curSubFolder = sourceSubFolder{j};

    sourceDir = strcat(curDir, separator, sourceFolderName, separator, curSubFolder);

    cd(sourceDir)
    fileList = dir;
    cd(curDir)

    targetDir = strcat(curDir, separator, '..', separator, '..', separator, '..', separator, 'mad_ws', separator, 'src', separator, curSubFolder);
    if ~isfolder(targetDir)
        mkdir(targetDir);
    end
    
    for i = 1:length(fileList)
        fileName = fileList(i).name;
        if strcmpi(fileName, 'cmakelists.txt') || strcmpi(fileName, '.') || strcmpi(fileName, '..')
            continue
        else
            curSource = strcat(sourceDir, separator, fileName);
            curTarget = strcat(targetDir, separator, fileName);
            status = copyfile(curSource, curTarget, 'f');
            if ~status
                warning('Copy of %s failed', curTarget);
            end
        end
    end
    fprintf('Copied %s\n', curSubFolder);
end