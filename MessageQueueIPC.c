#include "MessageQueueIPC.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>

static int MessageQueueIPC_send_impl(MessageQueueIPC_t* self, const void* data, size_t size, unsigned int priority) {
    if (!self || !data || self->mqdes == (mqd_t)-1) {
        fprintf(stderr, "MessageQueueIPC::send: Invalid parameters\n");
        return -1;
    }

    if (mq_send(self->mqdes, (const char*)data, size, priority) == -1) {
        fprintf(stderr, "MessageQueueIPC::send: mq_send failed: %s\n", strerror(errno));
        return -1;
    }

    return 0;
}

static ssize_t MessageQueueIPC_receive_impl(MessageQueueIPC_t* self, void* buffer, size_t size, unsigned int* priority) {
    if (!self || !buffer || self->mqdes == (mqd_t)-1) {
        fprintf(stderr, "MessageQueueIPC::receive: Invalid parameters\n");
        return -1;
    }

    ssize_t bytes_read = mq_receive(self->mqdes, (char*)buffer, size, priority);
    if (bytes_read == -1) {
        if (errno != EAGAIN && errno != EWOULDBLOCK) {
            fprintf(stderr, "MessageQueueIPC::receive: mq_receive failed: %s\n", strerror(errno));
        }
        return -1;
    }

    return bytes_read;
}

static void MessageQueueIPC_close_impl(MessageQueueIPC_t* self) {
    if (self && self->mqdes != (mqd_t)-1) {
        mq_close(self->mqdes);
        self->mqdes = (mqd_t)-1;
    }
}

static void MessageQueueIPC_unlink_impl(MessageQueueIPC_t* self) {
    if (self && self->queueName[0] != '\0') {
        mq_unlink(self->queueName);
    }
}

static void MessageQueueIPC_destroy_impl(MessageQueueIPC_t* self) {
    if (self) {
        MessageQueueIPC_close_impl(self);
        memset(self, 0, sizeof(MessageQueueIPC_t));
        self->mqdes = (mqd_t)-1;
    }
}

static MessageQueueIPC_VTable_t MessageQueueIPC_vtable = {
    .send = MessageQueueIPC_send_impl,
    .receive = MessageQueueIPC_receive_impl,
    .close = MessageQueueIPC_close_impl,
    .unlink = MessageQueueIPC_unlink_impl,
    .destroy = MessageQueueIPC_destroy_impl,
};

int MessageQueueIPC_init(MessageQueueIPC_t* mq, const char* name, int flags, long max_msg, long msg_size) {
    if (!mq || !name) {
        fprintf(stderr, "MessageQueueIPC::init: Invalid parameters\n");
        return -1;
    }

    memset(mq, 0, sizeof(MessageQueueIPC_t));
    mq->vtable = &MessageQueueIPC_vtable;
    mq->mqdes = (mqd_t)-1;

    struct mq_attr attr;
    memset(&attr, 0, sizeof(attr));
    attr.mq_flags = O_NONBLOCK;  
    attr.mq_maxmsg = max_msg > 0 ? max_msg : 10;
    attr.mq_msgsize = msg_size > 0 ? msg_size : 1024;
    attr.mq_curmsgs = 0;

    memset(mq->queueName, 0, sizeof(mq->queueName));
    
    if (name[0] == '/') {
        strncpy(mq->queueName, name, sizeof(mq->queueName) - 1);
    } else {
        snprintf(mq->queueName, sizeof(mq->queueName), "/%s", name);
    }

    mq->mqdes = mq_open(mq->queueName, flags, 0644, &attr);
    if (mq->mqdes == (mqd_t)-1) {
        fprintf(stderr, "MessageQueueIPC::init: mq_open failed for %s: %s\n", mq->queueName, strerror(errno));
        return -1;
    }

    mq->isOwner = 0;
    printf("MessageQueueIPC::init: Queue '%s' initialized successfully\n", mq->queueName);
    return 0;
}

MessageQueueIPC_t* MessageQueueIPC_new(const char* name, int flags, long max_msg, long msg_size) {
    MessageQueueIPC_t* self = (MessageQueueIPC_t*)malloc(sizeof(MessageQueueIPC_t));
    if (!self) {
        fprintf(stderr, "MessageQueueIPC::new: Memory allocation failed\n");
        return NULL;
    }

    if (MessageQueueIPC_init(self, name, flags, max_msg, msg_size) == -1) {
        free(self);
        return NULL;
    }

    return self;
}

void MessageQueueIPC_delete(MessageQueueIPC_t* mq) {
    if (mq) {
        if (mq->vtable && mq->vtable->destroy) {
            mq->vtable->destroy(mq);
        }
        free(mq);
    }
}
