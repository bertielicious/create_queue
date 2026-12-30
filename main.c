#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"

/*A queue is a temporary storage area that allows tasks to exchange data safely.
The process is:

Create a queue using xQueueCreate().
Task 1 sends data using xQueueSend().
Task 2 receives data using xQueueReceive().
FreeRTOS manages the queue automatically.*/

// Handle used to access our queue
QueueHandle_t myQueue;

// =====================================================
// TASK 1 - SEND DATA TO QUEUE
// Runs on Core 0
// =====================================================
void sender_task(void *pvParameters)
{
    int number = 0;

    while (1)
    {
        // Increase the number
        number++;

        // Send the number to the queue
        if (xQueueSend(myQueue, &number, pdMS_TO_TICKS(100)) == pdTRUE)// Queue to send data to, Address of the variable containing the data, Maximum time to wait if the queue is full
        {
            printf("Sender: Sent %d\n", number);
        }
        else
        {
            printf("Sender: Queue full!\n");
        }

        // Wait 1 second
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

// =====================================================
// TASK 2 - RECEIVE DATA FROM QUEUE
// Runs on Core 1
// =====================================================

void receiver_task(void *pvParameters)
{
    int receivedNumber;

    while (1)
    {
        // Wait for data to arrive in the queue
        if (xQueueReceive(myQueue, &receivedNumber, portMAX_DELAY) == pdTRUE)//Queue to receive data from,  Address where received data will be stored, Wait indefinitely for data
        {
            printf("Receiver: Received %d\n", receivedNumber);
        }
    }
}

// =====================================================
// MAIN FUNCTION
// =====================================================

void app_main(void)
{
    /* Create a queue that holds 10 integers
    This creates a queue capable of holding 10 integers.
    10 is the maximum number of items.
    sizeof(int) specifies the size of each item.
    For example, if an integer occupies 4 bytes, the queue has storage for 40 bytes of data.*/

    myQueue = xQueueCreate(10, sizeof(int));

    // Check queue creation succeeded
    if (myQueue == NULL)
    {
        printf("Failed to create queue!\n");
        return;
    }

    printf("Queue created successfully\n");

    // Create sender task on Core 0
    xTaskCreatePinnedToCore(
        sender_task,       // Task function
        "Sender Task",     // Task name
        4096,              // Stack size in bytes
        NULL,              // Parameters
        5,                 // Priority
        NULL,              // Task handle
        0                  // Core 0
    );

    // Create receiver task on Core 1
    xTaskCreatePinnedToCore(
        receiver_task,     // Task function
        "Receiver Task",   // Task name
        4096,              // Stack size in bytes
        NULL,              // Parameters
        5,                 // Priority
        NULL,              // Task handle
        1                  // Core 1
    );
}
/*
Queue created successfully
Sender: Sent 1
I (245) main_task: Returned from app_main()
Receiver: Received 1
Sender: Sent 2
Receiver: Received 2
Sender: Sent 3
Receiver: Received 3
Sender: Sent 4
Receiver: Received 4
Sender: Sent 5
*/