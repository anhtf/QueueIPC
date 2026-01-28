#include "MessageQueueIPC.h"
#include "Defined.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>
#include <stdint.h>
#include <chrono>

void sleep_ms(int ms) {
    usleep(ms * 1000);
}

int main() {
    MessageQueueIPC_t* queueDatabox2Main = MessageQueueIPC_new("/databox2main_queue", O_CREAT | O_RDWR, 
                                                               10, sizeof(Databox2MainKPMessageType));
    if (!queueDatabox2Main) {
        fprintf(stderr, "Failed to create Databox->Main queue\n");
        return 1;
    }
    
    MessageQueueIPC_t* queueMain2Databox = MessageQueueIPC_new("/main2databox_queue", O_CREAT | O_RDWR,
                                                               10, sizeof(Main2DataboxMessageType));
    if (!queueMain2Databox) {
        fprintf(stderr, "Failed to create Main->Databox queue\n");
        MessageQueueIPC_delete(queueDatabox2Main);
        return 1;
    }

    printf("=== Databox Process Started ===\n");
    printf("Gửi/Nhận messages mỗi 10ms (Using C OOP lib)\n");
    printf("==================================================\n");

    int messageCount = 0;
    
    while (1) {
        Databox2MainKPMessageType msgSend;
        memset(&msgSend, 0, sizeof(msgSend));
        msgSend.yc_laser = 0x01;
        msgSend.Vtilt = 10.5f + (messageCount * 0.1f);
        msgSend.Vpan = 20.3f + (messageCount * 0.2f);
        msgSend.Tilt = 30.0f + (messageCount * 0.05f);
        msgSend.Pan = 40.0f + (messageCount * 0.15f);
        msgSend.debugLoaiDan = 0x06;
        msgSend.gocNghiengRoll = 5.5f;
        msgSend.gocNghiengVelocity = 2.3f;
        msgSend.id = messageCount;
        msgSend.timeStamp = std::chrono::system_clock::now();

        if (MessageQueueIPC_send(queueDatabox2Main, &msgSend, sizeof(Databox2MainKPMessageType), 1) == 0) {
            printf("[SEND] Databox->Main [#%5d] Vtilt=%.2f Vpan=%.2f Tilt=%.2f Pan=%.2f\n",
                   messageCount, msgSend.Vtilt, msgSend.Vpan, msgSend.Tilt, msgSend.Pan);
        } else {
            fprintf(stderr, "[ERROR] Failed to send message to Main queue\n");
        }

        Main2DataboxMessageType msgReceive;
        memset(&msgReceive, 0, sizeof(msgReceive));
        ssize_t receivedSize = MessageQueueIPC_receive(queueMain2Databox, &msgReceive, 
                                                       sizeof(Main2DataboxMessageType), NULL);
        
        if (receivedSize > 0) {
            printf("[RECV] Main->Databox [#%5d] laserResult=%.2f tilt=%.2f ele=%.2f azi=%.2f\n",
                   messageCount, msgReceive.laserResult, msgReceive.tilt, msgReceive.ele, msgReceive.azi);
        } else {
            printf("[WAIT] Main->Databox: No message available (non-blocking mode)\n");
        }

        messageCount++;

        sleep_ms(10);
    }

    MessageQueueIPC_delete(queueDatabox2Main);
    MessageQueueIPC_delete(queueMain2Databox);

    return 0;
}
