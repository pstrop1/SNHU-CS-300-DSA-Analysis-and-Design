#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <algorithm>
#include <cctype>
#include <unordered_set>
#include <vector>

using namespace std;

// Struct used to store course information.
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prereqs;
};

// Node struct used in the binary search tree to store courses.
struct Node {
    Course course;
    Node* left;
    Node* right;

	// Constructor to initialize a node with a course.
    explicit Node(const Course& aCourse)
        : course(aCourse), left(nullptr), right(nullptr) {
    }
};

// Binary search tree class to store courses.
class BinarySearchTree {
private:
	// Root node of the binary search tree.
    Node* root;

	// Recursive helper function to insert a course into the binary search tree.
    Node* insertNode(Node* node, const Course& course) {
		// If the current node is null, create a new node with the course.
        if (node == nullptr) {
            return new Node(course);
        }

		// If the course number is less than the current node's course number, insert it in the left subtree.
        if (course.courseNumber < node->course.courseNumber) {
            node->left = insertNode(node->left, course);
        }
		// If the course number is greater, insert it in the right subtree.
        else if (course.courseNumber > node->course.courseNumber) {
            node->right = insertNode(node->right, course);
        }
        
        return node;
    }

	// Recursive helper function to search for a course in the binary search tree.
    const Course* searchNode(Node* node, const string& courseNumber) const {
		// If the current node is null, the course was not found.
        if (node == nullptr) {
            return nullptr;
        }

		// If the course number matches the current node's course number, return the course.
        if (courseNumber == node->course.courseNumber) {
            return &node->course;
        }

		// If the course number is less than the current node's course number, search in the left subtree.
        if (courseNumber < node->course.courseNumber) {
            return searchNode(node->left, courseNumber);
        }
        
        // If the course number is greater than the current node's course number, search in the right subtree.
        return searchNode(node->right, courseNumber);
    }
    
    // Recursive helper function to print the courses in order.
    void printInOrder(Node* node) const {
		// If the current node is null, return.
        if (node == nullptr) {
            return;
        }

		// Print the left subtree, then the current node, then the right subtree.
        printInOrder(node->left);
        cout << node->course.courseNumber << ", " << node->course.courseName << endl;
        printInOrder(node->right);
    }
    
    // Recursive helper function to delete all nodes in the tree.
    void deleteTree(Node* node) {
		// If the current node is null, return.
        if (node == nullptr) {
            return;
        }

		// Recursively delete the left and right subtrees, then delete the current node.
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

	// Public interface for the binary search tree.
public:
	// Constructor to initialize the binary search tree with a null root.
    BinarySearchTree() : root(nullptr) {}
    
    // Destructor to clear the binary search tree.
    ~BinarySearchTree() {
        clear();
    }

	// Inserts a course into the binary search tree.
    void insertCourse(const Course& course) {
        root = insertNode(root, course);
    }

	// Searches for a course in the binary search tree by course number.
    const Course* searchCourse(const string& courseNumber) const {
        return searchNode(root, courseNumber);
    }

	// Prints the list of courses in order.
    void printCourseList() const {
        printInOrder(root);
    }

	// Clears the binary search tree by deleting all nodes and setting the root to null.
    void clear() {
        deleteTree(root);
        root = nullptr;
    }
};

// Trims leading and trailing whitespace from a string.
string trimString(const string& text) {
	// Find the first non-whitespace character.
    size_t first = text.find_first_not_of(" \t\r\n");

	// If the string is all whitespace, return an empty string.
    if (first == string::npos) {
        return "";
    }

	// Find the last non-whitespace character.
    size_t last = text.find_last_not_of(" \t\r\n");

	// Return the substring between the first and last non-whitespace characters.
    return text.substr(first, last - first + 1);
}

// Converts a string to uppercase so that course numbers are case-insensitive.
string convertToUpperCase(string text) {
	// Use a lambda function to convert each character to uppercase.
    transform(text.begin(), text.end(), text.begin(),
        [](unsigned char ch) { return static_cast<char>(toupper(ch)); });

	// Return the modified string.
    return text;
}

// Splits a CSV line into tokens, trimming whitespace from each token.
vector<string> splitLine(const string& line) {
	// Create a vector to hold the tokens and a stringstream to read the line.
    vector<string> tokens;
    string token;
    stringstream stream(line);

	// Read each field from the stream, trimming whitespace and adding it to the tokens vector.
    while (getline(stream, token, ',')) {
        tokens.push_back(trimString(token));
    }

    // Preserve a final empty field when the line ends in a comma.
    if (!line.empty() && line.back() == ',') {
        tokens.push_back("");
    }
    
	// Return the vector of tokens.
    return tokens;
}

// Loads courses from a CSV file into the binary search tree, ensuring that all prerequisites exist in the file.
bool loadCourseData(const string& fileName, BinarySearchTree& courseTree) {
	// Open the input file for reading.
    ifstream inputFile(fileName);

	// Check if the file was opened successfully.
    if (!inputFile.is_open()) {
		// If the file could not be opened, print an error message and return false.
        cout << "Error: Could not open file " << fileName << "! Check file name and try again." << endl;
        return false;
    }

	// Vector to hold the courses and a set to track unique course numbers.
    vector<Course> courses;
    unordered_set<string> courseNumbers;
    string line;
    int lineNumber = 0;

	// First pass: read the file and validate the data.
    while (getline(inputFile, line)) {
		// Increment the line number for error reporting.
        ++lineNumber;

		// Skip empty lines to avoid processing them.
        if (trimString(line).empty()) {
            continue;
        }
        
		// Split the line into tokens.
        vector<string> tokens = splitLine(line);

		// Validate that the line has at least two tokens (course number and course name) and that they are not empty.
        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
			// If the line is invalid, print an error message with the line number and return false.
            cout << "Error: Course data on line " << lineNumber << "is invalid!" << endl;
            return false;
        }

		// Create a Course object and populate it with the course number, course name, and prerequisites.
        Course course;
        course.courseNumber = convertToUpperCase(tokens[0]);
        course.courseName = tokens[1];

		// Check for duplicate course numbers
        if (courseNumbers.find(course.courseNumber) != courseNumbers.end()) {
			// If a duplicate course number is found, print an error message with the line number and return false.
            cout << "Error: Duplicate course number found for course number, " << course.courseNumber
                << " on line " << lineNumber << "." << endl;
            return false;
        }

		// Add the course number to the set of course numbers to track uniqueness.
        courseNumbers.insert(course.courseNumber);

		// Add any prerequisites to the course's prereqs vector, converting them to uppercase for consistency.
        for (size_t i = 2; i < tokens.size(); ++i) {
			// Only add non-empty prerequisites to the course's prereqs vector.
            if (!tokens[i].empty()) {
                course.prereqs.push_back(convertToUpperCase(tokens[i]));
            }
        }
        
        // Add the course to the courses vector.
        courses.push_back(course);
    }

	// Check if any courses were loaded from the file.
    if (courses.empty()) {
		// If no courses were found, print an error message and return false.
        cout << "Error: No courses found in the data file." << endl;
        return false;
    }

	// Second pass: validate that all prerequisites exist in the course numbers set.
    for (const Course& course : courses) {
		// Check each prerequisite for the current course.
        for (const string& prerequisite : course.prereqs) {
			// If a prerequisite is not found in the course numbers set, print an error message and return false.
            if (courseNumbers.find(prerequisite) == courseNumbers.end()) {
                cout << "Error: The prerequisite " << prerequisite << " for the course "
                    << course.courseNumber << " could not be found in the data file." << endl;
                return false;
            }
        }
    }

	// If all validations pass, clear the existing course tree.
    courseTree.clear();

	// Insert the validated courses into the binary search tree.
    for (const Course& course : courses) {
        courseTree.insertCourse(course);
    }

	// Close the input file after processing.
    inputFile.close();
    return true;
}

// Displays the main menu options to the user.
void displayMenu() {
    cout << endl;
    cout << "1. Load Data Structure." << endl;
    cout << "2. Print Course List." << endl;
    cout << "3. Print Course." << endl;
    cout << "9. Exit" << endl;
    cout << "What would you like to do? ";
}

// Displays the details of a course, including its course number, name, and prerequisites.
void displayCourse(const Course& course) {
    cout << course.courseNumber << ", " << course.courseName << endl;
    cout << "Prerequisites: ";

	// If the course has no prerequisites, print "None". Otherwise, print the list of prerequisites separated by commas.
    if (course.prereqs.empty()) {
        cout << "None";
    }
    else {
		// Loop through the prerequisites and print them, adding a comma between each one except for the last.
        for (size_t i = 0; i < course.prereqs.size(); ++i) {
            cout << course.prereqs[i];
            if (i + 1 < course.prereqs.size()) {
                cout << ", ";
            }
        }
    }
    cout << endl;
}

// Main function that runs the course planner application, allowing users to load course data, print course lists, and view course details.
int main() {
	// Create an instance of the BinarySearchTree to store courses and a flag to track if data has been loaded.
    BinarySearchTree courseTree;
    bool dataLoaded = false;
    string choice;

	// Print a welcome message to the user.
    cout << "Welcome to the course planner." << endl;

	// Main loop that continues until the user chooses to exit.
    while (true) {
		// Display the menu and get the user's choice.
        displayMenu();
        getline(cin, choice);
        choice = trimString(choice);

		// Handle the user's choice using a series of if-else statements.
        if (choice == "1") {
			// If user input is 1, prompt the user for the course data file name and attempt to load the data into the binary search tree.
            string fileName;
            cout << "Enter the course data file name: ";
            getline(cin, fileName);
            fileName = trimString(fileName);
            
			// Check if the file name is empty and display an error message if it is.
            if (fileName.empty()) {
                cout << "Error: The file name is required to load course data." << endl;
            }
			// Attempt to load the course data from the specified file and update the dataLoaded flag accordingly.
            else if (loadCourseData(fileName, courseTree)) {
                dataLoaded = true;
				cout << "Course data loaded successfully." << endl;
            }
        }
		// If user input is 2, print the course list if data has been loaded; otherwise, prompt the user to load data first.
        else if (choice == "2") {
			// If data has not been loaded, display an error message prompting the user to load the course data first.
            if (!dataLoaded) {
                cout << "Error: Load the course data first using option 1!" << endl;
            }
			// If data has been loaded, print the course list from the binary search tree.
            else {
                cout << "Here is a sample schedule:" << endl;
                courseTree.printCourseList();
            }
        }
		// If user input is 3, prompt the user for a course number and display the course details if found; otherwise, display an error message.
        else if (choice == "3") {
			// If data has not been loaded, display an error message prompting the user to load the course data first.
            if (!dataLoaded) {
                cout << "Error: Load the course data first using option 1!" << endl;
            }
			// If data has been loaded, prompt the user for a course number and search for it in the binary search tree.
            else {
                string courseNumber;
                cout << "What course do you want to know about? ";
                getline(cin, courseNumber);

				// Trim whitespace and convert the course number to uppercase for case-insensitive searching.
                courseNumber = convertToUpperCase(trimString(courseNumber));

				// Search for the course in the binary search tree
                const Course* course = courseTree.searchCourse(courseNumber);

				// If the course is not found, display an error message indicating that the course was not found.
                if (course == nullptr) {
                    cout << "The course " << courseNumber << " could not be found." << endl;
                }
				// If the course is found, display its details using the displayCourse function.
                else {
                    displayCourse(*course);
                }
            }
        }
		// If user input is 9, exit the program with a thank you message.
        else if (choice == "9") {
            cout << "Thank you for using the course planner!" << endl;
            break;
        }
		// If the user input does not match any valid option, display an error message indicating that the choice is not valid.
        else {
            cout << choice << " is not a valid option." << endl;
        }
    }
	// Return 0 to indicate successful program termination.
    return 0;
}