#include <iostream>
#include <sched.h>
#include <linux/sched.h>
#include <unistd.h>
#include <sys/syscall.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <cstring>
#include <sys/stat.h>
#include <sys/mount.h>
#include <cstdlib>

typedef struct s_container
{
    int StackSize;
    char *StackAddr;
    char *LastAddr;
    char **envp;

} t_container;

void init_container(t_container *data, char **envp)
{
    data->StackSize = 1024 * 1024;
    data->StackAddr = static_cast<char *>(malloc(data->StackSize));
    if(!data->StackAddr)
        perror("malloc"), exit(127);
    data->LastAddr  = data->StackAddr + data->StackSize;
    data->envp = envp;

}
int exec_data(void *data)
{
    t_container *Container = static_cast<t_container *>(data);
    char * const args[] = {const_cast<char *>("/bin/bash"), const_cast<char *>("-i"),NULL};

    chroot("/");
    if(mount(NULL, "/", NULL, MS_REC | MS_PRIVATE , NULL) == -1)
        perror("mount");
    if(mount("proc", "/proc", "proc", 0, NULL) == -1)
        perror("mount");
    if(chdir(getenv("HOME")) == -1)
        perror("chdir");
    if(sethostname("minicontainer", strlen("minicontainer")) == -1)
        perror("sethostname");
    if(execve("/bin/bash", args, Container->envp) == -1)
       return (free(Container->StackAddr), perror("execve"), exit(1), 1);
    return (0);
}

void create_namespace(int (fun)(void *), t_container *components)
{
    std::cout << "entering inside a namespace" << std::endl;
    int pid = clone(fun, components->LastAddr, CLONE_NEWUTS | CLONE_NEWNS | CLONE_NEWPID | SIGCHLD | CLONE_NEWIPC | CLONE_NEWCGROUP | CLONE_NEWUSER ,  components);
    waitpid(pid, NULL, 0);
}

int main(int argc, char **argv, char **envp)
{
    t_container test;
    init_container(&test, envp);
    create_namespace(exec_data, &test);
    free(test.StackAddr);
    return 0;
}