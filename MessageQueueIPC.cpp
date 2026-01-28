#include "MessageQueueIPC.hpp"
#include <iostream>
#include <cerrno>

MessageQueueIPC::MessageQueueIPC(const std::string& name, int flags, long max_msg, long msg_size)
    : queueName(name), isOwner(false) {

    struct mq_attr attr;
    attr.mq_flags = 0;
    attr.mq_maxmsg = max_msg;
    attr.mq_msgsize = msg_size;
    attr.mq_curmsgs = 0;

    if (queueName.empty() || queueName[0] != '/') {
        queueName = "/" + queueName;
    }

    mqdes = mq_open(queueName.c_str(), flags, 0644, &attr);
    if (mqdes == (mqd_t)-1) {
        std::cerr << "mq_open failed for " << queueName << ": " << strerror(errno) << std::endl;
    }
}

MessageQueueIPC::~MessageQueueIPC() {
    closeQueue();
}

bool MessageQueueIPC::send(const void* data, size_t size, unsigned int priority) {
    if (mqdes == (mqd_t)-1) return false;

    if (mq_send(mqdes, (const char*)data, size, priority) == -1) {
        std::cerr << "mq_send failed: " << strerror(errno) << std::endl;
        return false;
    }
    return true;
}

ssize_t MessageQueueIPC::receive(void* buffer, size_t size, unsigned int* priority) {
    if (mqdes == (mqd_t)-1) return -1;

    ssize_t bytes_read = mq_receive(mqdes, (char*)buffer, size, priority);
    if (bytes_read == -1) {
        if (errno != EAGAIN) {
             std::cerr << "mq_receive failed: " << strerror(errno) << std::endl;
        }
    }
    return bytes_read;
}

void MessageQueueIPC::closeQueue() {
    if (mqdes != (mqd_t)-1) {
        mq_close(mqdes);
        mqdes = (mqd_t)-1;
    }
}

void MessageQueueIPC::unlinkQueue() {
    mq_unlink(queueName.c_str());
}
