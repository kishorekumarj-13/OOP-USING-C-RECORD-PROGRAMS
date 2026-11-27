#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <atomic>
#include <chrono>

using namespace std;

queue<int> dataQueue;
mutex queueMutex;
condition_variable queueCV;

const int TOTAL_ITEMS = 8;

atomic<int> generatedCount(0);
atomic<bool> productionDone(false);

// Producer function
void producerTask()
{
    for (int i = 1; i <= TOTAL_ITEMS; i++)
    {
        this_thread::sleep_for(
            chrono::milliseconds(150));

        {
            lock_guard<mutex> guard(queueMutex);

            dataQueue.push(i * 5);
            generatedCount++;

            cout << "Generated: " << i * 5 << endl;
        }

        queueCV.notify_one();
    }

    productionDone = true;
    queueCV.notify_all();
}

// Consumer function
void consumerTask()
{
    while (true)
    {
        unique_lock<mutex> guard(queueMutex);

        queueCV.wait(guard, []
        {
            return !dataQueue.empty() || productionDone;
        });

        if (dataQueue.empty() && productionDone)
            break;

        int value = dataQueue.front();
        dataQueue.pop();

        guard.unlock();

        cout << "Processed: " << value << endl;
    }
}

int main()
{
    cout << "Multi-Threaded Producer-Consumer Demo Started\n"
        << endl;

    thread producerThread(producerTask);
    thread consumerThread(consumerTask);

    producerThread.join();
    consumerThread.join();

    cout << "\nTotal Items Generated: "
        << generatedCount << endl;

    cout << "Producer-Consumer Demo Completed"
        << endl;

    return 0;
}
