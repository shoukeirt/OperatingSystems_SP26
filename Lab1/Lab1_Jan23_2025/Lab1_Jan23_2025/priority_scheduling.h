#pragma once
#include <string>

using std::string;

class Priority_Scheduling

{
	// attributes
	string device_name;
	int start_ms;
	int execution_ms;
	int priority;
	int cpu_start_time;
	int end_time_ms;
	int wait_time;
	int response_time;
	bool completed;

public:
	//constructor
	Priority_Scheduling(string in_name, int in_start_ms, 
		int in_execution_ms, int in_priority, int in_wait_time = 0, 
		int in_response_time = 0, int in_cpu_start = 0, int in_end_time = 0, 
		bool in_completed = false);


	//method
	string show_name();
	int show_start();
	int show_execution();
	int show_priority();
	int show_wait();
	int show_response();
	void calc_wait();
	void calc_response();
	void set_cpu_start(int time);
	void set_end_time(int time);
	void set_completed(bool status);
	bool is_completed();

	//destructor
	~Priority_Scheduling();
};