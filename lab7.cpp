#include "lab7.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <queue>
#include <math.h>

using namespace std;

void Scheduler::execute()
{
    for (int i = 0; i < schedulongPoliceis.size(); i++)
    {
        clearTables();
        if (schedulongPoliceis[i].first == 1)
        {
            FCFS();
            if (type == "trace")
                trace(1, -1);
            else
                stats(1, -1);
        }
        else if (schedulongPoliceis[i].first == 2)
        {
            RR(schedulongPoliceis[i].second);
            if (type == "trace")
                trace(2, schedulongPoliceis[i].second);
            else
                stats(2, schedulongPoliceis[i].second);
        }
        else if (schedulongPoliceis[i].first == 3)
        {
            SPN();
            if (type == "trace")
                trace(3, -1);
            else
                stats(3, -1);
        }
        else if (schedulongPoliceis[i].first == 4)
        {
            SRT();
            if (type == "trace")
                trace(4, -1);
            else
                stats(4, -1);
        }
        else if (schedulongPoliceis[i].first == 5)
        {
            HRRN();
            if (type == "trace")
                trace(5, -1);
            else
                stats(5, -1);
        }
    }
}
void Scheduler::trace(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 2)
    {
        if (argument > 10)
            cout << "RR-" << argument << " ";
        else
            cout << "RR-" << argument << "  ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 3)
    {
        cout << "SPN   ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 4)
    {
        cout << "SRT   ";
        printHeader();
        cout << '\n';
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 5)
    {
        cout << "HRRN  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 6)
    {
        cout << "FB-1  ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 7)
    {
        cout << "FB-2i ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
    else if (policy == 8)
    {
        cout << "Aging ";
        printHeader();
        cout << "\n";
        printTracing();
        printDashes();
        cout << "\n\n";
    }
}
void Scheduler::stats(int policy, int argument)
{
    if (policy == 1)
    {
        cout << "FCFS" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 2)
    {
        cout << "RR-" << argument << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 3)
    {
        cout << "SPN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 4)
    {
        cout << "SRT" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 5)
    {
        cout << "HRRN" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 6)
    {
        cout << "FB-1" << endl;
        printStats();
        cout << '\n';
    }
    else if (policy == 7)
    {
        cout << "FB-2i" << endl;
        printStats();
        cout << '\n';
    }
}
void Scheduler::FCFS()
{
    // First Come First Serve Scheduling
    int time = 0;
    int completed = 0;

    processorBusy = false; //At first, processor is idle

    //As long as schedular has time and processes not completed 
    while (time < maxSeconds && completed < numberOfProcesses)
    {
        //If new arrivals, push to queue and change status to waiting
        for (int process = 0; process < numberOfProcesses; process++)
        {
            if (processes[process].arrivalTime == time)
            {
                readyQueue.push(processes[process]);
                processes[process].processState = 'W';
            }
        }

        //If there is ready processes and processor is not busy, run one of them
        if (!readyQueue.empty() && !processorBusy)
        {
            currentProcess = readyQueue.front(); //FIFO
            readyQueue.pop();
            processes[currentProcess.id].processState = 'R';
            processorBusy = true;
        }
        
        //If processor is busy, determine the running process for the printing and reduce it's remaining time 
        if (processorBusy){
            processesPrintingArray[currentProcess.id * maxSeconds + time] = '*';
            processes[currentProcess.id].remainingTime--;
            
            //Loop over all waiting processes, and write their state in printing array
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'W' && processes[i].id != currentProcess.id ){
                processesPrintingArray[i * maxSeconds + time] = '.';
                processes[i].waitingTime++;    //Increment their waiting time
            }
            }

            //Is the current process finished, mark its state as completed and calculate its stats
            if (processes[currentProcess.id].remainingTime == 0)
            {
                processes[currentProcess.id].finishTime = time + 1;
                processes[currentProcess.id].turnAroundTime = processes[currentProcess.id].finishTime - processes[currentProcess.id].arrivalTime;
                processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)processes[currentProcess.id].serveTime;

                processes[currentProcess.id].processState = 'C';
                processorBusy = false;
                completed++;
            }
        }
        time++;
    }
}

void Scheduler::RR(int quantum)
{
    // Round Robin Scheduling
    int time = 0;
    int completed = 0;
    int currentQuantum = 0; //Assisting Var

    processorBusy = false; //At first, processor is idle

    //As long as schedular has time and processes not completed 
    while (time < maxSeconds && completed < numberOfProcesses)
    {
        //If new arrivals, push to queue and change status to waiting
        for (int process = 0; process < numberOfProcesses; process++)
        {
            if (processes[process].arrivalTime == time)
            {
                readyQueue.push(processes[process]);
                processes[process].processState = 'W';
            }
        }
        
        //Check for the quantum after pushing new process for the round to be correct
        if (currentQuantum == quantum)
        {
            processes[currentProcess.id].processState = 'W';
            readyQueue.push(processes[currentProcess.id]);
            processorBusy = false;
            currentQuantum = 0;
            processes[currentProcess.id].q = 0;
        }

        //If there is ready processes and processor is not busy, run one of them, and set its quantum to 0
        if (!readyQueue.empty() && !processorBusy)
        {
            currentProcess = readyQueue.front();
            readyQueue.pop();
            processes[currentProcess.id].processState = 'R';
            processes[currentProcess.id].q = 0;
            currentQuantum = 0;
            processorBusy = true;
        }

        //If processor is busy, determine the running process for the printing and reduce it's remaining time 
        if (processorBusy){
            processesPrintingArray[currentProcess.id * maxSeconds + time] = '*';
            processes[currentProcess.id].remainingTime--;
            processes[currentProcess.id].q++;
            currentQuantum++;
                        
            //Loop over all waiting processes, and write their state in printing array
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'W' && processes[i].id != currentProcess.id ){
                processesPrintingArray[i * maxSeconds + time] = '.';
                processes[i].waitingTime++;
            }
            }

            //Is the current process finished, mark its state as completed and calculate its stats
            if (processes[currentProcess.id].remainingTime == 0)
            {
                processes[currentProcess.id].finishTime = time + 1;
                processes[currentProcess.id].turnAroundTime = processes[currentProcess.id].finishTime - processes[currentProcess.id].arrivalTime;
                processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)processes[currentProcess.id].serveTime;

                processes[currentProcess.id].processState = 'C';
                processorBusy = false;
                completed++;
                currentQuantum = 0;
            }
        }
        time++;
    }
}

void Scheduler::SPN()
{
    // Shortest Process Next Scheduling
    int time = 0;
    int completed = 0;

    processorBusy = false; //At first, processor is idle

    //Clear the priority queue at start
    while (!readyPriorityQueue.empty()) 
        readyPriorityQueue.pop();

    //As long as schedular has time and processes not completed 
    while (time < maxSeconds && completed < numberOfProcesses)
    {
        //If new arrivals, push to queue and change status to waiting
        for (int process = 0; process < numberOfProcesses; process++)
        {
            if (processes[process].arrivalTime == time)
            {
                //Use negative serveTime for min-heap behavior
                readyPriorityQueue.push({-processes[process].serveTime, processes[process].id});
                processes[process].processState = 'W';
            }
        }

        //If there is ready processes and processor is not busy, run the smallest of them
        if (!readyPriorityQueue.empty() && !processorBusy)
        {
            auto current = readyPriorityQueue.top();
            readyPriorityQueue.pop();
            currentProcess = processes[current.second];
            processes[currentProcess.id].processState = 'R';
            processorBusy = true;
        }
        
        //If processor is busy, determine the running process for the printing and reduce it's remaining time 
        if (processorBusy){
            processesPrintingArray[currentProcess.id * maxSeconds + time] = '*';
            processes[currentProcess.id].remainingTime--;
            
            //Loop over all waiting processes, and write their state in printing array
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'W' && processes[i].id != currentProcess.id ){
                processesPrintingArray[i * maxSeconds + time] = '.';
                processes[i].waitingTime++;    //Increment their waiting time
            }
            }

            //Is the current process finished, mark its state as completed and calculate its stats
            if (processes[currentProcess.id].remainingTime == 0)
            {
                processes[currentProcess.id].finishTime = time + 1;
                processes[currentProcess.id].turnAroundTime = processes[currentProcess.id].finishTime - processes[currentProcess.id].arrivalTime;
                processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)processes[currentProcess.id].serveTime;

                processes[currentProcess.id].processState = 'C';
                processorBusy = false;
                completed++;
            }
        }
        time++;
    }
}

void Scheduler::SRT()
{
    // Shortest Remaining Time Scheduling
    int time = 0;
    int completed = 0;
    Process shortestProcess;

    processorBusy = false; //At first, processor is idle

    //Clear the priority queue at start
    while (!readyPriorityQueue.empty()) 
        readyPriorityQueue.pop();

    //As long as schedular has time and processes not completed 
    while (time < maxSeconds && completed < numberOfProcesses)
    {
        //If new arrivals, push to queue and change status to waiting
        for (int process = 0; process < numberOfProcesses; process++)
        {
            if (processes[process].arrivalTime == time)
            {
                //Use negative remainingTime for min-heap behavior
                processes[process].remainingTime = processes[process].serveTime;
                readyPriorityQueue.push({-processes[process].remainingTime, processes[process].id});
                processes[process].processState = 'W';
            }
        }

        //If there is ready processes, pop both current and shortest
        if (!readyPriorityQueue.empty())
        {
            auto current = readyPriorityQueue.top();
            shortestProcess = processes[current.second];
            //If processor is not busy, run the shortest remaining time
            if(!processorBusy)
            {
                currentProcess = shortestProcess;
                readyPriorityQueue.pop();
                processorBusy = true;
            }
        
        }

        //If processor is busy, determine the running process for the printing and reduce it's remaining time 
        if (processorBusy){
            if (!readyPriorityQueue.empty())
            {
                auto current = readyPriorityQueue.top();
                shortestProcess = processes[current.second];            
            }
            if (shortestProcess.id != currentProcess.id){
            //If equals, assign the one waited more
            if (shortestProcess.remainingTime < currentProcess.remainingTime || 
                (shortestProcess.remainingTime == currentProcess.remainingTime && 
                shortestProcess.arrivalTime < currentProcess.arrivalTime))
            {
                currentProcess.processState = 'W';
                readyPriorityQueue.pop();
                readyPriorityQueue.push({-currentProcess.remainingTime, currentProcess.id});
                currentProcess = shortestProcess;
                processes[currentProcess.id].processState = 'R';
            }
        }
            processesPrintingArray[currentProcess.id * maxSeconds + time] = '*';
            processes[currentProcess.id].remainingTime--;
            
            //Loop over all waiting processes, and write their state in printing array
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'W' && processes[i].id != currentProcess.id ){
                    processesPrintingArray[i * maxSeconds + time] = '.';
                    processes[i].waitingTime++;    //Increment their waiting time
            }
            }

            //Is the current process finished, mark its state as completed and calculate its stats
            if (processes[currentProcess.id].remainingTime == 0)
            {
                processes[currentProcess.id].finishTime = time + 1;
                processes[currentProcess.id].turnAroundTime = processes[currentProcess.id].finishTime - processes[currentProcess.id].arrivalTime;
                processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)processes[currentProcess.id].serveTime;

                processes[currentProcess.id].processState = 'C';
                processorBusy = false;
                completed++;
            }
        }
        time++;
    }
}

void Scheduler::HRRN()
{
    // Highest Response Ratio Next Scheduling
    int time = 0;
    int completed = 0;
    Process nextProcess;

    processorBusy = false; //At first, processor is idle

    //Clear the priority queue at start
    while (!readyPriorityQueue.empty()) 
        readyPriorityQueue.pop();

    //As long as schedular has time and processes not completed 
    while (time < maxSeconds && completed < numberOfProcesses)
    {
        //If new arrivals, push to queue and change status to waiting
        for (int process = 0; process < numberOfProcesses; process++)
        {
            if (processes[process].arrivalTime == time){
                processes[process].waitingTime = 0;
                processes[process].processState = 'W';
            }
        }
        //Clear the priority queue at start
        while (!readyPriorityQueue.empty()) 
            readyPriorityQueue.pop();

        for (int process = 0; process < numberOfProcesses; process++)
        {
            if(processes[process].processState == 'W'){
                processes[process].responseRatio = (processes[process].waitingTime + processes[process].serveTime)/ processes[process].serveTime;
                readyPriorityQueue.push({processes[process].responseRatio, processes[process].id});
            }
        }

        //If there is ready processes, pop both current and shortest
        if (!readyPriorityQueue.empty())
        {
            auto current = readyPriorityQueue.top();
            nextProcess = processes[current.second];
            //If processor is not busy, run the one with greatest ratio
            if(!processorBusy)
            {
                currentProcess = nextProcess;
                readyPriorityQueue.pop();
                processorBusy = true;
            }
        
        }

        //If processor is busy, determine the running process for the printing and reduce it's remaining time 
        if (processorBusy){
            processesPrintingArray[currentProcess.id * maxSeconds + time] = '*';
            processes[currentProcess.id].remainingTime--;
            
            //Loop over all waiting processes, and write their state in printing array
            for (int i = 0; i < numberOfProcesses; i++)
            {
                if (processes[i].processState == 'W' && processes[i].id != currentProcess.id ){
                    processesPrintingArray[i * maxSeconds + time] = '.';
                    processes[i].waitingTime++;    //Increment their waiting time
            }
            }

            //Is the current process finished, mark its state as completed and calculate its stats
            if (processes[currentProcess.id].remainingTime == 0)
            {
                processes[currentProcess.id].finishTime = time + 1;
                processes[currentProcess.id].turnAroundTime = processes[currentProcess.id].finishTime - processes[currentProcess.id].arrivalTime;
                processes[currentProcess.id].NormTurnTime = processes[currentProcess.id].turnAroundTime / (float)processes[currentProcess.id].serveTime;

                processes[currentProcess.id].processState = 'C';
                processorBusy = false;
                completed++;
            }
        }
        time++;
    }
}

void Scheduler::printTracing()
{
    for (int process = 0; process < numberOfProcesses; process++)
    {
        cout << processes[process].processName << "     |";
        for (int time = 0; time < maxSeconds; time++)
            cout << *(processesPrintingArray + process * maxSeconds + time) << '|';
        cout << " \n";
    }
}
void Scheduler::printStats()
{
    float sum, mean, sum2;
    cout << "Process    |";
    for (int i = 0; i < numberOfProcesses; i++)
        cout << "  " << processes[i].processName << "  |";
    cout << endl;
    cout << "Arrival    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].arrivalTime << "  |";
        else
            cout << " " << processes[i].arrivalTime << "  |";
    }
    cout << endl;
    cout << "Service    |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].arrivalTime < 10)
            cout << "  " << processes[i].serveTime << "  |";
        else
            cout << " " << processes[i].serveTime << "  |";
    }
    cout << " Mean|" << endl;
    cout << "Finish     |";
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].finishTime >= 10)
            cout << " " << processes[i].finishTime << "  |";
        else
            cout << "  " << processes[i].finishTime << "  |";
    }
    cout << "-----|" << endl;
    cout << "Turnaround |";
    for (int i = 0; i < numberOfProcesses; i++)
    {

        if (processes[i].turnAroundTime >= 10)
            cout << " " << (int)processes[i].turnAroundTime << "  |";
        else
            cout << "  " << (int)processes[i].turnAroundTime << "  |";
        sum += processes[i].turnAroundTime;
    }
    cout << fixed;
    cout << setprecision(2);
    mean = (sum * 1.0) / numberOfProcesses;
    if (mean >= 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
    cout << "NormTurn   |";
    sum2 = 0;
    for (int i = 0; i < numberOfProcesses; i++)
    {
        if (processes[i].NormTurnTime > 10)
            cout << processes[i].NormTurnTime << "|";
        else
            cout << " " << processes[i].NormTurnTime << "|";
        sum2 += (processes[i].NormTurnTime * 1.0);
    }

    mean = (sum2 * 1.0) / numberOfProcesses;
    if (mean > 10)
        cout << mean << "|";
    else
        cout << " " << mean << "|";
    cout << endl;
}
void Scheduler::clearTables()
{

    for (int i = 0; i < numberOfProcesses; i++)
    {
        for (int j = 0; j < maxSeconds; j++)
            *(processesPrintingArray + i * maxSeconds + j) = ' ';
    }
    for (int i = 0; i < numberOfProcesses; i++)
    {
        processes[i].finishTime = 0;
        processes[i].turnAroundTime = 0;
        processes[i].NormTurnTime = 0;
        processes[i].processState = ' ';
        processes[i].remainingTime = processes[i].serveTime;
    }
    processorBusy = false;
    while (!readyQueue.empty())
        readyQueue.pop();
    while (!readyPriorityQueue.empty())
        readyPriorityQueue.pop();
}
void Scheduler::splitPolicyAndParameter(string str)
{
    string w = "";
    pair<int, int> policies;
    bool parameterExists = false;
    policies.second = -1;
    for (int i = 0; i < str.length(); i++)
    {
        if (str[i] == '-')
        {
            parameterExists = true;
            policies.first = stoi(w);
            w = "";
        }
        else if (str[i] == ',')
        {
            if (parameterExists)
                policies.second = stoi(w);
            else
            {
                policies.first = stoi(w);
                policies.second = -1;
            }
            w = "";
            schedulongPoliceis.push_back(policies);
            parameterExists = false;
        }
        else
            w = w + str[i];
    }
    if (parameterExists)
        policies.second = stoi(w);
    else
        policies.first = stoi(w);
    schedulongPoliceis.push_back(policies);
}
void Scheduler::splitPrcoessAndTimes(string str, int id)
{
    Process process;
    string w = "";
    process.processName = str[0];
    for (int i = 2; i < str.length(); i++)
    {
        if (str[i] == ',')
        {
            process.arrivalTime = stoi(w);
            w = "";
        }
        else
            w = w + str[i];
    }
    processorBusy = false;
    process.processState = ' ';
    if (schedulongPoliceis[0].first == 8)
    {
        process.priority = stoi(w);
        process.currentPriority = stoi(w);
    }
    else
        process.serveTime = stoi(w);
    process.remainingTime = process.serveTime;
    process.waitingTime = 0;
    process.id = id;
    processes.push_back(process);
}
void Scheduler::readFile()
{
    processorBusy = false;
    string temp1, temp2;
    cin >> type;
    cin >> temp1;
    splitPolicyAndParameter(temp1);
    cin >> maxSeconds;
    cin >> numberOfProcesses;

    for (int i = 0; i < numberOfProcesses; i++)
    {
        cin >> temp2;
        splitPrcoessAndTimes(temp2, i);
    }
    processesPrintingArray = new char[numberOfProcesses * maxSeconds];
    currentProcess.processName = 0;
    currentProcess.q = 0;
    clearTables();
}
void Scheduler::printHeader()
{
    for (int i = 0; i < maxSeconds + 1; i++)
        cout << i % 10 << ' ';
    cout << "\n";
    printDashes();
}
void Scheduler::printDashes()
{
    cout << "------------------------------------------------";
}
int main(void)
{
    Scheduler scheduler;
    scheduler.readFile();
    scheduler.execute();
    return 0;
}