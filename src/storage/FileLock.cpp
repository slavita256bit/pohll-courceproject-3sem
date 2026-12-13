#include "FileLock.h"
#include <fcntl.h>
#include <sys/file.h>
#include <unistd.h>

// Занятие lock-файла (блокирующе)
FileLock::FileLock(const String& lock_path)
{
    fd = ::open(lock_path.begin(), O_CREAT | O_RDWR, 0666);
    if (fd >= 0)
        ::flock(fd, LOCK_EX);
}

// Снятие блокировки
FileLock::~FileLock()
{
    if (fd >= 0)
    {
        ::flock(fd, LOCK_UN);
        ::close(fd);
    }
}
