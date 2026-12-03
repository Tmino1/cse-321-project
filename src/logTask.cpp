
//Logs the current state of the robot to printf

/*
    Basically this task need to read the current state of the self-balancing robot and use printf to print the 
    state to the serial monitor

    The current state of the self-balancing robot consist of all our differnt variables like imu readings for the robot's tilt and 
    rotational velocity, the error term calculated from our PID task, etc.

    it'll probably source these variables from their respective tasks via a queue
*/
#include "imu.h"
#include "pid.h"

void logTask (){

    int16_t dataTilt;
    int16_t dataVelocity;
    float errorTerm;
    EncoderSample encoderValue;
    float effortTerm;

    //Queues from the IMUTask that hold the tilt position and the rotational velocity measured
    extern QueueHandle_t dataTiltQueue;
    extern QueueHandle_t dataVelocityQueue;

    //Queues from the pid task for the error, encoder, and effort values
    extern QueueHandle_t errorQueue;
    extern QueueHandle_t encoderQueue;
    extern QueueHandle_t effortQueue;


    while(1){


        if(xQueueReceive(dataTiltQueue, &dataTilt, pdMS_TO_TICKS(10)) == pdPASS){
            Serial.print("Tilt: ");
            Serial.println(dataTilt);
            Serial.println();
        }else{
            Serial.println("No data in queue");
        }


        if(xQueueReceive(dataVelocityQueue, &dataVelocity, pdMS_TO_TICKS(10)) == pdPASS){
            Serial.print("Tilt velocity: ");
            Serial.println(dataVelocity);
            Serial.println();
        }else{
            Serial.println("No data in queue");
        }


        if(xQueueReceive(errorQueue, &errorTerm, pdMS_TO_TICKS(10)) == pdPASS){
            Serial.print("error term: ");
            Serial.println(errorTerm);
            Serial.println();
        }else{
            Serial.println("No data in queue");
        }


        if(xQueueReceive(encoderQueue, &encoderValue, pdMS_TO_TICKS(10)) == pdPASS){
            Serial.print("left encoder value: ");
            Serial.println(encoderValue -> left);
            Serial.println(encoderValue -> right);
            Serial.println();
        }else{
            Serial.println("No data in queue");
        }


        if(xQueueReceive(effortQueue, &effortTerm, pdMS_TO_TICKS(10)) == pdPASS){
            Serial.print("effort term: ");
            Serial.println(effortTerm);
            Serial.println();
        }else{
            Serial.println("No data in queue");
        }



        vTaskDelay(pdMS_TO_TICKS(100));
    }
}