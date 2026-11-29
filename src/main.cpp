#include <Arduino.h>
#include "imu.h"
#include "tasks.h"


void setup() {
    Serial.begin(115200);
    while(!Serial);     //this simply waits for the Serial monitor to fully start up
    
    imuTaskInit();    // creates the queues and initializes the sensor

/*offsets gathered  ax = -1041
                    ay = -14
                    az =  5106
                    gx = 452
                    gy = 145
                    gz = 1*/

    //we can also create the ImuTask
    xTaskCreate(vImuTask, "ImuTask", 8192, NULL, 1, NULL);
}

void loop() {
    // keep empty
}

