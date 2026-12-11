
from os import path, walk
import glob

def list_files_in_directory(directory,FileFormat):
    """
    List all files in a directory and its subfolders using glob.

    Args:
        directory (str): The path to the directory to start the search.

    Returns:
        List[str]: A list of file paths.
    """
    search_pattern = path.join(directory, '**', '*')
    file_list = glob.glob(search_pattern, recursive=True)
    return [file for file in file_list if path.isfile(file) if file.endswith(FileFormat)]

def finder (seachPath,FileFormat=""):
    
    FileListOffInteres = []
    for Folders, Subfolders, Files in walk(path.join(seachPath)):
        for file in Files:
            if FileFormat != "":
                if file.endswith(FileFormat):
                    FileListOffInteres.append(str(Folders)+"\\"+str(file))

            elif FileFormat == "":
                if file == Files[-1]:
                    FileListOffInteres.append([Folders]+Files)

                
        if "Folders" not in locals():
            
            Files = list_files_in_directory(seachPath,FileFormat)
            for file in Files:
                if file.endswith(FileFormat):
                    FileListOffInteres.append(file)

    return FileListOffInteres
