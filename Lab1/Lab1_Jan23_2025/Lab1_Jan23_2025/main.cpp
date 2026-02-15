#include <iostream>
#include <string>
#include "priority_scheduling.h"

using std::cout;
using std::cin;
using std::size;
using std::endl;
using std::string;

int main() {

	//initiate counters
	int clock = 0;
	int completed_tasks = 0;
	int tasks;
	cout << "How many tasks do you have to run? " << endl;
	cin >> tasks;

	//need to have user set number of tasks, and attributes. Store it in a dynamic array on the heap
	Priority_Scheduling** devices = new Priority_Scheduling * [tasks];

	//receive inputs from user 
	for (int i = 0; i < tasks; i++) {
		cout << "what is the name of your device? " << endl;
		string device_name;
		cin >> device_name;
		cout << "What is the starting time of " << device_name << "?" << endl;
		int start_time;
		cin >> start_time;
		cout << "What is the execution time of " << device_name << "?" << endl;
		int execution_time;
		cin >> execution_time;
		cout << "Finally, what is the priority value of " << device_name << "?" << endl;
		int priority_val;
		cin >> priority_val;
		devices[i] = new Priority_Scheduling(device_name, start_time, execution_time, priority_val);
	}


    while (completed_tasks < tasks) {
        int selected = -1;
        int highest_priority = 1000; 

        for (int i = 0; i < tasks; i++) {
            // check if task has arrived and not completed
            if (devices[i]->show_start() <= clock && !devices[i]->is_completed()) {
                // check lower priority value 
                if (devices[i]->show_priority() < highest_priority) {
                    highest_priority = devices[i]->show_priority();
                    selected = i;
                }
            }
        }

        // advance the clock if there is no task that arrived 
        if (selected == -1) {
            int next_arrival = 1000;
            for (int i = 0; i < tasks; i++) {
                if (!devices[i]->is_completed() && devices[i]->show_start() < next_arrival) {
                    next_arrival = devices[i]->show_start();
                }
            }
            clock = next_arrival;
            continue;
        }

        // run calculation and clock functions
        devices[selected]->set_cpu_start(clock);
        devices[selected]->calc_wait(); // qaiting time = cpu start - task start (From assignment 1 PDF)
        clock += devices[selected]->show_execution(); // advance clock by execution time of task
        devices[selected]->set_end_time(clock);
        // response time = end time - task start time (From assignment 1 PDF)
        devices[selected]->calc_response(); 
        devices[selected]->set_completed(true);
        //increase count 
        completed_tasks++;
    }


	//display simulation results
	cout << "DEVICE		|	START	|	EXECUTION	|	PRIORITY	|   WAIT         |   RESPONSE" << endl;
	for (int i = 0; i <= tasks; i++) {
		cout << devices[i]->show_name() << " 	|	" 
            << devices[i]->show_start() << " ms" 
            << "	|	" << devices[i]->show_execution() << " ms" << "		|	" 
            << devices[i]->show_priority() << "   		|	" <<  devices[i]->show_wait() 
            << " ms" << "     |   " << devices[i]->show_response() << " ms" << endl;
	}

	return 0;
}