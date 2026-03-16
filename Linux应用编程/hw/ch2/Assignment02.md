1. Job 1
    1. 在课程本地仓库目录下创建目录``{学号}_Linux2023``
    1. 在其中建立文件foo并将其内容变为``自己的学号+空行+文件/etc/passwd的内容``
    1. 修改foo的权限，使得当前用户只能读但不能写和执行该文件，而其他用户对其没有任何操作权限
    1. 设置foo的修改时间为``2023年09月22日``（其他不变）
    1. 建立一个secret目录，并在其中创建文件seeme,写入一些信息，使得除创建用户外任何人都不能看到这个文件（尝试用另外一个用户登录Linux系统，并查看seeme文件）

2. Job 2
    1. 在``{学号}_Linux2023``目录下为seeme文件创建一个硬链接see-hlink
    1. 在see-hlink中输入内容``change at see-hlink``，之后查看seeme的内容
    1. 使用另一个账户登录系统，分别查看see-hlink和seeme文件的内容
    1. 回到主用户登录系统，在``{学号}_Linux2023``目录下为seeme创建一个符号链接see-slink，并修改seeme的内容为``change at see-slink``
    1. 使用另一个账户登录系统，分别查看see-hlink和see-slink
    1. 回到主用户登录系统，将seeme文件删除，查看see-slink、see-hlink，哪个依然能够显示原先seeme的内容？
    1. 将``{学号}_Linux2023``目录打包成一个压缩文档``{学号}_Linux2023.tar.gz``并将其复制到``{学号}_Linux2023``目录中

3. Commit
    1. Commit并push到自己的gitee仓库（如果没有先Fork）
    1. Pull request到课程git仓库的**CH02**分支