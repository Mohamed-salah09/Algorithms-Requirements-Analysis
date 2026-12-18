// Lecture 7: activity selection, earliest finish time first. O(n log n).
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Activity {
    string name;
    int start, finish;
};

vector<string> selectActivities(vector<Activity> a) {
    sort(a.begin(), a.end(),
         [](const Activity& x, const Activity& y) { return x.finish < y.finish; });
    vector<string> chosen;
    int lastFinish = 0;
    for (const Activity& act : a)
        if (chosen.empty() || act.start >= lastFinish) {  // touching is allowed
            chosen.push_back(act.name);
            lastFinish = act.finish;
        }
    return chosen;
}

int main() {
    vector<Activity> lecture = {{"A1", 1, 4}, {"A2", 3, 5}, {"A3", 0, 6}, {"A4", 5, 7},
                                {"A5", 3, 9}, {"A6", 5, 9}, {"A7", 6, 10}, {"A8", 8, 11}};
    assert((selectActivities(lecture) == vector<string>{"A1", "A4", "A8"}));

    vector<Activity> practice = {{"X", 1, 3}, {"Y", 2, 5}, {"Z", 4, 6}, {"W", 5, 8}, {"V", 7, 9}};
    assert((selectActivities(practice) == vector<string>{"X", "Z", "V"}));
    assert(selectActivities({}).empty());

    for (const string& name : selectActivities(lecture)) cout << name << ' ';
    cout << '\n';
}
