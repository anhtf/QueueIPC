#ifndef MESSAGEQUEUEIPC_H
#define MESSAGEQUEUEIPC_H

#include <mqueue.h>
#include <stddef.h>
#include <sys/types.h>

#ifdef __cplusplus
extern "C"
{
#endif

    typedef struct MessageQueueIPC_VTable_s
    {
        int (*send)(struct MessageQueueIPC_s *self, const void *data, size_t size, unsigned int priority);
        ssize_t (*receive)(struct MessageQueueIPC_s *self, void *buffer, size_t size, unsigned int *priority);
        void (*close)(struct MessageQueueIPC_s *self);
        void (*unlink)(struct MessageQueueIPC_s *self);
        void (*destroy)(struct MessageQueueIPC_s *self);
    } MessageQueueIPC_VTable_t;

    typedef struct MessageQueueIPC_s
    {
        mqd_t mqdes;
        char queueName[256];
        int isOwner;
        MessageQueueIPC_VTable_t *vtable;
    } MessageQueueIPC_t;

    MessageQueueIPC_t *MessageQueueIPC_new(const char *name, int flags, long max_msg, long msg_size);
    void MessageQueueIPC_delete(MessageQueueIPC_t *mq);
    int MessageQueueIPC_init(MessageQueueIPC_t *mq, const char *name, int flags, long max_msg, long msg_size);

#define MessageQueueIPC_send(mq, data, size, priority) \
    ((mq) && (mq)->vtable && (mq)->vtable->send ? (mq)->vtable->send((mq), (data), (size), (priority)) : -1)

#define MessageQueueIPC_receive(mq, buffer, size, priority) \
    ((mq) && (mq)->vtable && (mq)->vtable->receive ? (mq)->vtable->receive((mq), (buffer), (size), (priority)) : -1)

#define MessageQueueIPC_close(mq)                        \
    do                                                   \
    {                                                    \
        if ((mq) && (mq)->vtable && (mq)->vtable->close) \
            (mq)->vtable->close((mq));                   \
    } while (0)

#define MessageQueueIPC_unlink(mq)                        \
    do                                                    \
    {                                                     \
        if ((mq) && (mq)->vtable && (mq)->vtable->unlink) \
            (mq)->vtable->unlink((mq));                   \
    } while (0)

#define MessageQueueIPC_destroy(mq)                        \
    do                                                     \
    {                                                      \
        if ((mq) && (mq)->vtable && (mq)->vtable->destroy) \
            (mq)->vtable->destroy((mq));                   \
    } while (0)

#ifdef __cplusplus
}
#endif

#endif
