import os
 
path = os.getcwd()

def split_file_name(file_name):
    prefix_str = ""
    suffix_str = ""
    mfName = ""

    if '/' in file_name:
        #print(file_name)
        prefix_str, suffix_str = file_name.rsplit('/', 1)
        prefix_str = prefix_str + '/'
    else:
        suffix_str = file_name

    if '.' in suffix_str:
        mfName, suffix_str = suffix_str.rsplit('.', 1)
        suffix_str = '.' + suffix_str

    # print("prefix_str: ", prefix_str, "\nmfName: ", mfName, "\nsuffix_str: ", suffix_str)
    return prefix_str, mfName, suffix_str


def get_filelist(dir):
 
    Filelist = []
    for home, dirs, files in os.walk(path):
        for filename in files:
 
            # 文件名列表，包含完整路径
            Filelist.append(os.path.join(home, filename))
            # # 文件名列表，只包含文件名
            # Filelist.append( filename)
    return Filelist


if __name__ =="__main__":
 
    Filelist = get_filelist(dir)
    print(len( Filelist))
    for file in  Filelist :
        _, mname, _ = split_file_name(file)
        print(mname)
