#include <stdio.h>
#include <fcntl.h>
#include <semaphore.h>
#include <sys/stat.h>
int main(void) {
    umask(077); sem_unlink("/ftlcnote_t");
    sem_t* s = sem_open("/ftlcnote_t", O_CREAT | O_EXCL, 0666, 1);
    if (s == SEM_FAILED) { perror("sem_open"); return 1; }
    struct stat st; int r = stat("/dev/shm/sem.ftlcnote_t", &st);
    sem_unlink("/ftlcnote_t");
    printf("%d %o\n", r, st.st_mode & 0777);
}
