#include "priority_scheduling.h"
#include <iostream>

using std::cout;
using std::cin;
using std::endl;


Priority_Scheduling::Priority_Scheduling(string in_name, 
	int in_start_ms, int in_execution_ms, int in_priority, 
	int in_wait_time, int in_response_time, int in_cpu_start, 
	int in_end_time, bool in_completed) {

	//given values
	device_name = in_name;
	start_ms = in_start_ms;
	execution_ms = in_execution_ms;
	priority = in_priority;
	
	//calculated values
	response_time = 0;
	cpu_start_time = 0;
	wait_time = 0;
	end_time_ms = 0;
	completed = false;
}

//method
string Priority_Scheduling::show_name() {
	return device_name;
}

int Priority_Scheduling::show_start() {
	return start_ms;
}
int Priority_Scheduling::show_execution() {
	return execution_ms;
}
int Priority_Scheduling::show_priority(){
	return priority;
}

int Priority_Scheduling::show_wait() {
	return wait_time;
}

void Priority_Scheduling::calc_wait() {
	wait_time = cpu_start_time - start_ms;
}

void Priority_Scheduling::calc_response() {
	response_time = end_time_ms - start_ms;
}


void Priority_Scheduling::set_cpu_start(int time) {
	cpu_start_time = time;

}
void Priority_Scheduling::set_end_time(int time) {
	end_time_ms = time;
}
void Priority_Scheduling::set_completed(bool status) {
	completed = status;
}
int Priority_Scheduling::show_response() {
	return response_time;
}

bool Priority_Scheduling::is_completed() {
	return completed;
}

//destructor
Priority_Scheduling::~Priority_Scheduling() {

}