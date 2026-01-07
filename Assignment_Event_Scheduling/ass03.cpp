#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

struct Event {
    int start;
    int end;
    int priority;
};

bool compareEvents(const Event& a, const Event& b) {
    if (a.end != b.end) {
        return a.end < b.end;
    }
    return a.priority > b.priority;
}

int main() {
    int n;
    cout << "Enter number of events " << endl;
    cin >> n;

    vector<Event> events(n);

    cout << "Enter start, end, priority for each event" << endl;
    for (int i = 0; i < n; i++) {
        cin >> events[i].start >> events[i].end >> events[i].priority;
    }

    sort(events.begin(), events.end(), compareEvents);

    vector<Event> chosen;     
    int lastEnd = -1000000000; 
    int totalPriority = 0;    

    for (int i = 0; i < n; i++) {
        if (events[i].start >= lastEnd) {
            chosen.push_back(events[i]);      
            lastEnd = events[i].end;         
            totalPriority += events[i].priority; 
        }
    }

    cout << "Number of selected events = " << chosen.size() << endl;
    cout << "Total priority = " << totalPriority << endl;
    cout << "Chosen events (start, end, priority)" << endl;
    for (int i = 0; i < (int)chosen.size(); i++) {
        cout << chosen[i].start << " "
            << chosen[i].end << " "
            << chosen[i].priority << endl;
    }

}
