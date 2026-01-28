#include "MessageQueueIPC.hpp"
#include "Defined.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <iomanip>

int main()
{
    try
    {
        MessageQueueIPC queueDatabox2Main("/databox2main_queue", O_CREAT | O_RDWR, 10, sizeof(Databox2MainKPMessageType));
        MessageQueueIPC queueMain2Databox("/main2databox_queue", O_CREAT | O_RDWR, 10, sizeof(Main2DataboxMessageType));

        std::cout << "=== Main Process Started ===" << std::endl;
        std::cout << "Gửi/Nhận messages mỗi 10ms (Using C++ lib)" << std::endl;
        std::cout << std::string(50, '=') << std::endl;

        int messageCount = 0;

        while (true)
        {
            auto now = std::chrono::high_resolution_clock::now();

            Databox2MainKPMessageType msgReceive;
            ssize_t receivedSize = queueDatabox2Main.receive(&msgReceive, sizeof(Databox2MainKPMessageType), nullptr);

            if (receivedSize > 0)
            {
                std::cout << "[RECV] Databox->Main [#" << std::setw(5) << messageCount << "] "
                          << "yc_laser=0x" << std::hex << (int)msgReceive.yc_laser << std::dec
                          << " Vtilt=" << msgReceive.Vtilt
                          << " Vpan=" << msgReceive.Vpan
                          << " Tilt=" << msgReceive.Tilt << std::endl;
            }
            else
            {
                std::cout << "[WAIT] Databox->Main: No message available (non-blocking mode)" << std::endl;
            }

            Main2DataboxMessageType msgSend;
            msgSend.laserResult = 100.5f + (messageCount * 0.5f);
            msgSend.laserRaw = 100.0f + (messageCount * 0.3f);
            msgSend.tilt = 15.0f + (messageCount * 0.1f);
            msgSend.ele = 25.0f + (messageCount * 0.15f);
            msgSend.azi = 35.0f + (messageCount * 0.2f);
            msgSend.vtilt = 5.5f;
            msgSend.vpan = 8.3f;
            msgSend.encoderTiltCanon = 45.0f;
            msgSend.imuVpan = 12.5f;

            if (queueMain2Databox.send(&msgSend, sizeof(Main2DataboxMessageType), 1))
            {
                std::cout << "[SEND] Main->Databox [#" << std::setw(5) << messageCount << "] "
                          << "laserResult=" << msgSend.laserResult
                          << " tilt=" << msgSend.tilt
                          << " ele=" << msgSend.ele
                          << " azi=" << msgSend.azi << std::endl;
            }
            else
            {
                std::cerr << "[ERROR] Failed to send message to Databox queue" << std::endl;
            }

            messageCount++;

            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }
    }
    catch (const std::exception &e)
    {
        std::cerr << "Exception caught in Main: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
