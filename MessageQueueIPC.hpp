#ifndef MESSAGEQUEUEIPC_HPP
#define MESSAGEQUEUEIPC_HPP

#include <string>
#include <vector>
#include <cstring>
#include <fcntl.h>
#include <sys/stat.h>
#include <mqueue.h>
#include <stdexcept>

class MessageQueueIPC {
public:
    MessageQueueIPC(const std::string& name, int flags, long max_msg = 10, long msg_size = 1024);
    ~MessageQueueIPC();

    bool send(const void* data, size_t size, unsigned int priority = 0);
    ssize_t receive(void* buffer, size_t size, unsigned int* priority = nullptr);
    void closeQueue();
    void unlinkQueue();

private:
    mqd_t mqdes;
    std::string queueName;
    bool isOwner;
};

#endif // MESSAGEQUEUEIPC_HPP
