#include <iostream>
#include <string>
using namespace std;

// ===================== BOOKING =====================
class Booking {
private:
    int bookingID;
    int customerID;
    int tourID;
    int seats;
    string status;

public:
    Booking() {
        bookingID = 0;
        customerID = 0;
        tourID = 0;
        seats = 0;
        status = "Pending";
    }

    Booking(int bID, int cID, int tID, int s) {
        bookingID = bID;
        customerID = cID;
        tourID = tID;
        seats = s;
        status = "Pending";
    }

    int getBookingID() { return bookingID; }
    int getCustomerID() { return customerID; }
    int getTourID() { return tourID; }
    int getSeats() { return seats; }
    string getStatus() { return status; }

    void setSeats(int s) { seats = s; }
    void setStatus(string st) { status = st; }

    void display() {
        cout << "Booking ID : " << bookingID << endl;
        cout << "Customer ID: " << customerID << endl;
        cout << "Tour ID    : " << tourID << endl;
        cout << "Seats      : " << seats << endl;
        cout << "Status     : " << status << endl;
        cout << "-----------------------" << endl;
    }
};

class BookingNode {
public:
    Booking data;
    BookingNode* next;

    BookingNode(Booking b) {
        data = b;
        next = nullptr;
    }
};

// ===================== QUEUE (pending requests) =====================
class BookingQueue {
private:
    BookingNode* front;
    BookingNode* rear;

public:
    BookingQueue() {
        front = nullptr;
        rear = nullptr;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void enqueue(Booking b) {
        BookingNode* newNode = new BookingNode(b);
        if (isEmpty()) {
            front = newNode;
            rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    Booking dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return Booking();
        }
        BookingNode* temp = front;
        Booking b = temp->data;
        front = front->next;
        if (front == nullptr) {
            rear = nullptr;
        }
        delete temp;
        return b;
    }

    void display() {
        BookingNode* temp = front;
        if (temp == nullptr) {
            cout << "Queue is empty." << endl;
            return;
        }
        while (temp != nullptr) {
            temp->data.display();
            temp = temp->next;
        }
    }
};

// ===================== LIST (all bookings) =====================
class BookingList {
private:
    BookingNode* head;
    BookingNode* tail;

public:
    BookingList() {
        head = nullptr;
        tail = nullptr;
    }

    bool isEmpty() {
        return head == nullptr;
    }

    void addBooking(Booking b) {
        BookingNode* newNode = new BookingNode(b);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    BookingNode* findBooking(int id) {
        BookingNode* temp = head;
        while (temp != nullptr) {
            if (temp->data.getBookingID() == id) {
                return temp;
            }
            temp = temp->next;
        }
        return nullptr;
    }

    void displayAll() {
        if (isEmpty()) {
            cout << "No bookings yet." << endl;
            return;
        }
        BookingNode* temp = head;
        while (temp != nullptr) {
            temp->data.display();
            temp = temp->next;
        }
    }
};

// ===================== STACK (undo cancellations) =====================
// One record = "booking X was cancelled, and it used to be <status>"
class CancelAction {
private:
    int bookingID;
    string previousStatus;

public:
    CancelAction() {
        bookingID = 0;
        previousStatus = "";
    }

    CancelAction(int id, string prev) {
        bookingID = id;
        previousStatus = prev;
    }

    int getBookingID() { return bookingID; }
    string getPreviousStatus() { return previousStatus; }
};

class StackNode {
public:
    CancelAction data;
    StackNode* next;

    StackNode(CancelAction a) {
        data = a;
        next = nullptr;
    }
};

class UndoStack {
private:
    StackNode* top;

public:
    UndoStack() {
        top = nullptr;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    // Put a new action on TOP of the pile
    void push(CancelAction a) {
        StackNode* newNode = new StackNode(a);
        newNode->next = top;   // new node points at the old top
        top = newNode;         // new node becomes the top
    }

    // Take the action from the TOP of the pile
    CancelAction pop() {
        if (isEmpty()) {
            return CancelAction();
        }
        StackNode* temp = top;
        CancelAction a = temp->data;
        top = top->next;
        delete temp;
        return a;
    }
};

// ============ PLACEHOLDERS (Member 1 will replace these) ============
// Fake tours and customers so we can test without her code.
int tourIDs[3]   = {1, 2, 3};
int tourSeats[3] = {10, 5, 20};

int findTourIndex(int id) {
    for (int i = 0; i < 3; i++) {
        if (tourIDs[i] == id) return i;
    }
    return -1;
}

bool tourExists(int id) {
    return findTourIndex(id) != -1;
}

int getAvailableSeats(int id) {
    int i = findTourIndex(id);
    if (i == -1) return 0;
    return tourSeats[i];
}

void reduceSeats(int id, int n) {
    int i = findTourIndex(id);
    if (i != -1) tourSeats[i] -= n;
}

// NEW: gives seats back to the tour (used by cancel)
void restoreSeats(int id, int n) {
    int i = findTourIndex(id);
    if (i != -1) tourSeats[i] += n;
}

bool customerExists(int id) {
    return id >= 101 && id <= 105;   // fake customers 101 to 105
}

// Small helper for testing: shows remaining seats of the fake tours
void displayTourSeats() {
    cout << "--- Seats left per tour ---" << endl;
    for (int i = 0; i < 3; i++) {
        cout << "Tour " << tourIDs[i] << ": " << tourSeats[i] << " seats" << endl;
    }
}

// ===================== BOOKING MANAGER =====================
class BookingManager {
private:
    BookingQueue pendingQueue;   // the waiting line
    BookingList allBookings;     // the filing box
    UndoStack undoStack;         // the pile of cancelled actions
    int nextID;                  // auto-generated booking IDs

public:
    BookingManager() {
        nextID = 1;
    }

    // Take a request, check it, and put it in the line
    void createBooking() {
        int cID, tID, seats;

        cout << "Enter Customer ID: ";
        cin >> cID;
        if (!customerExists(cID)) {
            cout << "Customer not found." << endl;
            return;
        }

        cout << "Enter Tour ID: ";
        cin >> tID;
        if (!tourExists(tID)) {
            cout << "Tour not found." << endl;
            return;
        }

        cout << "Seats available: " << getAvailableSeats(tID) << endl;
        cout << "Enter number of seats: ";
        cin >> seats;
        if (seats <= 0 || seats > getAvailableSeats(tID)) {
            cout << "Not enough seats available." << endl;
            return;
        }

        Booking b(nextID, cID, tID, seats);   // status starts as Pending
        nextID++;

        allBookings.addBooking(b);   // permanent record
        pendingQueue.enqueue(b);     // waiting line

        cout << "Booking #" << b.getBookingID()
             << " created and added to the queue." << endl;
    }

    // Serve the person at the front of the line
    void processBooking() {
        if (pendingQueue.isEmpty()) {
            cout << "No pending bookings to process." << endl;
            return;
        }

        Booking next = pendingQueue.dequeue();

        // Find the REAL booking in the list (the queue only holds a copy)
        BookingNode* node = allBookings.findBooking(next.getBookingID());
        if (node == nullptr) {
            return;
        }

        // Skip it if it is no longer Pending (e.g. cancelled while waiting)
        if (node->data.getStatus() != "Pending") {
            cout << "Booking #" << next.getBookingID()
                 << " skipped (status: " << node->data.getStatus() << ")." << endl;
            return;
        }

        int tID = node->data.getTourID();
        int seats = node->data.getSeats();   // real seats, in case it was updated

        // Second check: seats may have been taken while waiting in line
        if (seats <= getAvailableSeats(tID)) {
            reduceSeats(tID, seats);
            node->data.setStatus("Confirmed");
            cout << "Booking #" << next.getBookingID() << " CONFIRMED." << endl;
        } else {
            node->data.setStatus("Cancelled");
            cout << "Booking #" << next.getBookingID()
                 << " CANCELLED: seats ran out while waiting." << endl;
        }
    }

    // Find one booking by ID and show it
    void searchBooking() {
        int id;
        cout << "Enter Booking ID to search: ";
        cin >> id;

        BookingNode* node = allBookings.findBooking(id);
        if (node == nullptr) {
            cout << "Booking #" << id << " not found." << endl;
            return;
        }

        cout << "--- Booking found ---" << endl;
        node->data.display();
    }

    // Change the number of seats on a Pending booking
    void updateBooking() {
        int id;
        cout << "Enter Booking ID to update: ";
        cin >> id;

        BookingNode* node = allBookings.findBooking(id);
        if (node == nullptr) {
            cout << "Booking #" << id << " not found." << endl;
            return;
        }

        if (node->data.getStatus() != "Pending") {
            cout << "Only Pending bookings can be updated. This one is "
                 << node->data.getStatus() << "." << endl;
            return;
        }

        int tID = node->data.getTourID();
        cout << "Current seats: " << node->data.getSeats() << endl;
        cout << "Seats available on tour: " << getAvailableSeats(tID) << endl;

        int newSeats;
        cout << "Enter new number of seats: ";
        cin >> newSeats;

        if (newSeats <= 0 || newSeats > getAvailableSeats(tID)) {
            cout << "Not enough seats available. Booking not changed." << endl;
            return;
        }

        node->data.setSeats(newSeats);
        cout << "Booking #" << id << " updated to " << newSeats << " seats." << endl;
    }

    // Cancel a booking (Pending or Confirmed) and remember it for undo
    void cancelBooking() {
        int id;
        cout << "Enter Booking ID to cancel: ";
        cin >> id;

        BookingNode* node = allBookings.findBooking(id);
        if (node == nullptr) {
            cout << "Booking #" << id << " not found." << endl;
            return;
        }

        string prev = node->data.getStatus();
        if (prev == "Cancelled") {
            cout << "Booking #" << id << " is already cancelled." << endl;
            return;
        }

        // Only Confirmed bookings have taken seats, so only they give seats back
        if (prev == "Confirmed") {
            restoreSeats(node->data.getTourID(), node->data.getSeats());
        }

        node->data.setStatus("Cancelled");
        undoStack.push(CancelAction(id, prev));   // remember it for undo

        cout << "Booking #" << id << " cancelled." << endl;
    }

    // Reverse the most recent cancellation
    void undoCancel() {
        if (undoStack.isEmpty()) {
            cout << "Nothing to undo." << endl;
            return;
        }

        CancelAction action = undoStack.pop();   // most recent cancel first

        BookingNode* node = allBookings.findBooking(action.getBookingID());
        if (node == nullptr || node->data.getStatus() != "Cancelled") {
            cout << "Nothing to undo for that booking." << endl;
            return;
        }

        if (action.getPreviousStatus() == "Confirmed") {
            int tID = node->data.getTourID();
            int seats = node->data.getSeats();

            // Someone else may have taken the seats since the cancel
            if (seats > getAvailableSeats(tID)) {
                cout << "Cannot undo: those seats have been taken by others." << endl;
                return;
            }
            reduceSeats(tID, seats);
            node->data.setStatus("Confirmed");
        } else {
            // It was Pending: put it back in the line
            node->data.setStatus("Pending");
            pendingQueue.enqueue(node->data);
        }

        cout << "Undo done: booking #" << action.getBookingID()
             << " is back to " << node->data.getStatus() << "." << endl;
    }

    void displayBookings() {
        allBookings.displayAll();
    }

    void displayPending() {
        pendingQueue.display();
    }
};

// ===================== MAIN (test menu) =====================
int main() {
    BookingManager manager;
    int choice;

    do {
        cout << "\n===== BOOKING MANAGEMENT =====" << endl;
        cout << "1. Create booking" << endl;
        cout << "2. Process next booking" << endl;
        cout << "3. Display all bookings" << endl;
        cout << "4. Display pending queue" << endl;
        cout << "5. Search booking" << endl;
        cout << "6. Update booking" << endl;
        cout << "7. Cancel booking" << endl;
        cout << "8. Undo last cancel" << endl;
        cout << "9. Show tour seats (test helper)" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: manager.createBooking(); break;
            case 2: manager.processBooking(); break;
            case 3: manager.displayBookings(); break;
            case 4: manager.displayPending(); break;
            case 5: manager.searchBooking(); break;
            case 6: manager.updateBooking(); break;
            case 7: manager.cancelBooking(); break;
            case 8: manager.undoCancel(); break;
            case 9: displayTourSeats(); break;
            case 0: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice." << endl;
        }
    } while (choice != 0);

    return 0;
}