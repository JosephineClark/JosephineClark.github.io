#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <cctype>
#include <map>
#include <set>
#include <queue>
#include <functional>

using namespace std;

struct Course {
string courseNumber;
string courseTitle;
vector<string> prerequisites;
};

struct Node {
Course course;
Node* left;
Node* right;

Node(const Course& c) : course(c), left(nullptr), right(nullptr) {}
};

class BST {
private:
Node* root = nullptr;

static string toUpper(string s) {
for (char& ch : s) ch = (char)toupper((unsigned char)ch);
return s;
}

static void trim(string& s) {
auto notSpace = [](unsigned char c) { return !isspace(c); };
s.erase(s.begin(), find_if(s.begin(), s.end(), notSpace));
s.erase(find_if(s.rbegin(), s.rend(), notSpace).base(), s.end());
}

Node* insert(Node* node, const Course& course) {
if (node == nullptr) return new Node(course);

string key = course.courseNumber;
string nodeKey = node->course.courseNumber;

if (key < nodeKey) node->left = insert(node->left, course);
else if (key > nodeKey) node->right = insert(node->right, course);
else {
// Duplicate course number: overwrite to be safe
node->course = course;
}
return node;
}

Node* search(Node* node, const string& courseNumber) const {
if (node == nullptr) return nullptr;
if (courseNumber == node->course.courseNumber) return node;
if (courseNumber < node->course.courseNumber) return search(node->left, courseNumber);
return search(node->right, courseNumber);
}

void inOrder(Node* node) const {
if (node == nullptr) return;
inOrder(node->left);
cout << node->course.courseNumber << ", " << node->course.courseTitle << endl;
inOrder(node->right);
}

void collectCourses(Node* node, vector<Course>& courses) const {
    if (node == nullptr) return;

    collectCourses(node->left, courses);
    courses.push_back(node->course);
    collectCourses(node->right, courses);
}

void destroy(Node* node) {
if (!node) return;
destroy(node->left);
destroy(node->right);
delete node;
}

public:
~BST() { destroy(root); }

void Clear() {
    destroy(root);
    root = nullptr;
}

void Insert(const Course& course) {
root = insert(root, course);
}

bool Contains(const string& courseNumber) const {
return search(root, courseNumber) != nullptr;
}

const Course* Find(const string& courseNumber) const {
Node* found = search(root, courseNumber);
return found ? &found->course : nullptr;
}

void PrintInOrder() const {
inOrder(root);
}

vector<Course> GetAllCourses() const {
    vector<Course> courses;
    collectCourses(root, courses);
    return courses;
}

static bool ParseCourseLine(const string& line, Course& outCourse) {
if (line.empty()) return false;

string token;
vector<string> fields;

stringstream ss(line);
while (getline(ss, token, ',')) {
trim(token);
fields.push_back(token);
}

// Must have at least: number, title
if (fields.size() < 2) return false;
if (fields[0].empty() || fields[1].empty()) return false;

outCourse.courseNumber = toUpper(fields[0]);
outCourse.courseTitle = fields[1];
outCourse.prerequisites.clear();

for (size_t i = 2; i < fields.size(); ++i) {
if (!fields[i].empty()) outCourse.prerequisites.push_back(toUpper(fields[i]));
}

return true;
}
};

static void PrintCourseDetails(const Course& c) {
cout << c.courseNumber << ", " << c.courseTitle << endl;

if (c.prerequisites.empty()) {
cout << "Prerequisites: None" << endl;
return;
}

cout << "Prerequisites: ";
for (size_t i = 0; i < c.prerequisites.size(); ++i) {
cout << c.prerequisites[i];
if (i + 1 < c.prerequisites.size()) cout << ", ";
}
cout << endl;
}

static bool LoadCoursesFromFile(const string& filename, BST& tree) {
ifstream file(filename);
if (!file.is_open()) {
cout << "Error: Could not open file '" << filename << "'." << endl;
return false;
}

vector<Course> parsedCourses;
string line;
int lineNum = 0;

while (getline(file, line)) {
++lineNum;
Course c;
if (!BST::ParseCourseLine(line, c)) {
cout << "Warning: Skipping invalid line " << lineNum << "." << endl;
continue;
}
parsedCourses.push_back(c);
}

// Insert into BST
for (const auto& c : parsedCourses) {
tree.Insert(c);
}

// Optional: warn if prereqs don't exist in file
for (const auto& c : parsedCourses) {
for (const auto& p : c.prerequisites) {
if (!tree.Contains(p)) {
cout << "Warning: Course " << c.courseNumber
<< " lists prerequisite " << p
<< " which was not found in the loaded data." << endl;
}
}
}

cout << "Loaded " << parsedCourses.size() << " course records." << endl;
return true;
}

static void PrintPrerequisiteOrder(const BST& tree) {
    vector<Course> courses = tree.GetAllCourses();

    if (courses.empty()) {
        cout << "No courses loaded." << endl;
        return;
    }

    map<string, Course> courseMap;
    map<string, vector<string>> graph;
    map<string, int> inDegree;

    // Initialize all courses.
    for (const Course & course: courses) {
        courseMap[course.courseNumber] = course;
        inDegree[course.courseNumber] = 0;
    }

    bool missingPrerequisite = false;

    // Build prerequisite-to-course relationships.
    for (const Course& course: courses) {
        set<string> uniquePrerequisites;

        for (const string& prerequisite : course.prerequisites) {
            if (courseMap.find(prerequisite) == courseMap.end()) {
                cout << "Missing prerequisite: " << prerequisite
                    << "required by " << course.courseNumber << endl;
                missingPrerequisite = true;
                continue;
            }

            // Avoid duplicate graph edges.
            if (uniquePrerequisites.insert(prerequisite).second) {
                graph[prerequisite].push_back(course.courseNumber);
                inDegree[course.courseNumber]++;
            }
        }
    }

    if (missingPrerequisite) {
        cout << "Cannot generate a complete course order." << endl;
        return;
    }

    // Courses with no remaining prerequisites come first.
    priority_queue<string, vector<string>, greater<string>> ready;

    for (const auto& entry : inDegree) {
        if (entry.second == 0) {
            ready.push(entry.first);
        }
    }

    vector<string> order;

    // Kahn's topological sorting algorithm.
    while (!ready.empty()) {
        string current = ready.top();
        ready.pop();

        order.push_back(current);

        for (const string& dependent : graph[current]) {
            inDegree[dependent]--;

            if (inDegree[dependent] == 0) {
                ready.push(dependent);
            }
        }
    }

    if (order.size() != courses.size()) {
        cout << "Error: Circular prerequisite dependency detected."
            << endl;
        return;
    }

    cout << "\nPrerequisite-Based Course Order:\n";
    for (size_t i = 0; i < order.size(); ++i) {
        const Course& course = courseMap.at(order[i]);

        cout << i + 1 << ". " << course.courseNumber
            << " - " << course.courseTitle << endl;
    }
}

int main() {
BST courseTree;
bool dataLoaded = false;
string filename;

cout << "Welcome to the ABCU Advising Assistance Program" << endl;

int choice = 0;
while (choice != 9) {
cout << "\nMenu:" << endl;
cout << " 1. Load Data Structure" << endl;
cout << " 2. Print Course List" << endl;
cout << " 3. Print Course" << endl;
cout << " 4. Print Prerequisite-Based Course Order" << endl;
cout << " 9. Exit" << endl;
cout << "\nEnter choice: ";

if (!(cin >> choice)) {
cin.clear();
cin.ignore(numeric_limits<streamsize>::max(), '\n');
cout << "Invalid input. Please enter a number." << endl;
continue;
}

if (choice == 1) {
cout << "Enter the file name: ";
cin >> filename;

courseTree.Clear(); // reset tree (fresh load)
dataLoaded = LoadCoursesFromFile(filename, courseTree);

} else if (choice == 2) {
if (!dataLoaded) {
cout << "Please load the data first (Option 1)." << endl;
continue;
}
cout << "\nHere is a sample schedule:\n" << endl;
courseTree.PrintInOrder();

} else if (choice == 3) {
if (!dataLoaded) {
cout << "Please load the data first (Option 1)." << endl;
continue;
}

cout << "What course do you want to know about? ";
string courseNum;
cin >> courseNum;
for (char& ch : courseNum) ch = (char)toupper((unsigned char)ch);

const Course* found = courseTree.Find(courseNum);
if (!found) {
cout << "Course not found." << endl;
} else {
PrintCourseDetails(*found);
}

} else if (choice == 4) {
if (!dataLoaded) {
cout << "Please load the data first (Option 1)." << endl;
continue;
}
PrintPrerequisiteOrder(courseTree);

} else if (choice == 9) {
cout << "Thank you for using the ABCU Advising Assistance Program!" << endl;

} else {
cout << "Invalid option. Please choose 1, 2, 3, 4, or 9." << endl;
}
}

return 0;
}
