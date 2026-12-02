#include "stm32f10x.h" // Device header
#include "Serial.h"
#include <math.h>

uint8_t Rx2Data;

int main(void)
{
    Serial_Init(); 

    while (1)
    {

        if (Serial_GetRxFlag() == 1)
        {

            if (dataType == 0 || date_Flag == 0)
            {
                if (Serial_RxPacket[0] == 0x00 || Serial_RxPacket[0] == 0x01)
                {
                    printf("NoTarget\n");
                }
                else if (Serial_RxPacket[0] == 0x02 || Serial_RxPacket[0] == 0x03)
                {
                    printf("MovingTarget\n");
                }

                uint16_t Target_distance = Serial_RxPacket[1] + (Serial_RxPacket[2] << 8);
                printf("Target_distance:%d\n", Target_distance);
            }
            else if (dataType == 1 || date_Flag == 1)
            {

                int i;
                printf("\nReceived Packet: ");
                for (i = 0; i < 72; i++)
                {
                    printf("%02X", Serial_RxPacket[i]);
                }
                printf("\n");

                for (int i = 0, j = 0; i < 63; j++)
                {
                    uint32_t power = Serial_RxPacket[8 + i] + (Serial_RxPacket[9 + i] << 8) + (Serial_RxPacket[10 + i] << 16) + (Serial_RxPacket[11 + i] << 24);
                    int power_2410s = log10(power) * 10;
                    HLK_2410s.RadarPower_2410s.Gate[j] = power_2410s;
                    i = i + 4;
                }

                if (Serial_RxPacket[3] == 0x00 || Serial_RxPacket[3] == 0x01)
                {
                    printf("NoTarget\n");
                }
                else if (Serial_RxPacket[3] == 0x02 || Serial_RxPacket[3] == 0x03)
                {
                    printf("MovingTarget\n");
                }

                uint16_t Target_distance = Serial_RxPacket[4] + (Serial_RxPacket[5] << 8);

                printf("Target_distance:%d\n", Target_distance);

                for (int i = 0; i < 16; i++)
                {
                    printf("%d gate_power:%d\n", i + 1, HLK_2410s.RadarPower_2410s.Gate[i]);
                }
            }
        }

        if (Serial2_GetRxFlag() == 1)
        {
            Rx2Data = Serial2_GetRxData();
            Serial2_SendByte(Rx2Data);
            Serial_SendByte(Rx2Data);
        }
    }
}
