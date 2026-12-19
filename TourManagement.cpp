#include <iostream>
#include <string>
using namespace std;

// Read text, including spaces.
string readText(const string& prompt)
{
    cout << prompt;
    string value;
    getline(cin, value);
    return value;
}

// Check that nothing except whitespace remains on the input line.
bool validLine()
{
    string remaining;
    getline(cin, remaining);
    for (int i = 0; i < (int)remaining.length(); i++)
    {
        if (remaining[i] != ' ' && remaining[i] != '\t' && remaining[i] != '\r')
            return false;
    }
    return true;
}

// Read an integer using cin, with basic input validation.
int readInt(const string& prompt)
{
    while (!cin.eof())
    {
        cout << prompt;
        int value;
        if (cin >> value)
        {
            if (validLine())
                return value;
        }
        else
        {
            if (cin.eof())
                return 0;
            cin.clear();
            string invalid;
            getline(cin, invalid);
        }
        cout << "Invalid number. Try again.\n";
    }
    return 0;
}

// Read a decimal number using the same approach.
double readPrice(const string& prompt)
{
    while (!cin.eof())
    {
        cout << prompt;
        double value;
        if (cin >> value)
        {
            if (validLine())
                return value;
        }
        else
        {
            if (cin.eof())
                return 0;
            cin.clear();
            string invalid;
            getline(cin, invalid);
        }
        cout << "Invalid number. Try again.\n";
    }
    return 0;
}


// =====================================================
// CUSTOMER MANAGEMENT: SINGLY LINKED LIST + HASH TABLE
// =====================================================

struct Customer
{
    int customerID;
    string name;
    string email;
    string phone;
    string password;
};

struct CustomerNode
{
    Customer data;
    CustomerNode* next;
};

class CustomerList
{
private:
    CustomerNode* head;
    int nextCustomerID;

public:
    CustomerList()
    {
        head = nullptr;
        nextCustomerID = 1001;
    }

    ~CustomerList()
    {
        while (head != nullptr)
        {
            CustomerNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    int countCustomers()
    {
        int count = 0;
        CustomerNode* temp = head;

        while (temp != nullptr)
        {
            count++;
            temp = temp->next;
        }
        return count;
    }

    int generateID()
    {
        return nextCustomerID++;
    }

    CustomerNode* insertAtEnd(Customer customer)
    {
        CustomerNode* newNode = new CustomerNode;
        newNode->data = customer;
        newNode->next = nullptr;

        if (head == nullptr)
        {
            head = newNode;
            return newNode;
        }

        CustomerNode* temp = head;
        while (temp->next != nullptr)
            temp = temp->next;

        temp->next = newNode;
        return newNode;
    }

    CustomerNode* search(int id)
    {
        CustomerNode* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.customerID == id)
                return temp;
            temp = temp->next;
        }

        return nullptr;
    }

    void display()
    {
        if (head == nullptr)
        {
            cout << "\nNo customers registered.\n";
            return;
        }

        cout << "\n========== CUSTOMER RECORDS ==========\n";
        CustomerNode* temp = head;

        while (temp != nullptr)
        {
            cout << "\nCustomer ID: " << temp->data.customerID
                 << "\nName: " << temp->data.name
                 << "\nEmail: " << temp->data.email
                 << "\nPhone: " << temp->data.phone
                 << "\n--------------------------------------\n";
            temp = temp->next;
        }
    }

    bool update(int id)
    {
        CustomerNode* customer = search(id);

        if (customer == nullptr)
            return false;

        cout << "Enter new name: ";
        getline(cin, customer->data.name);

        cout << "Enter new email: ";
        getline(cin, customer->data.email);

        cout << "Enter new phone: ";
        getline(cin, customer->data.phone);

        cout << "Customer updated successfully.\n";
        return true;
    }

    bool deleteCustomer(int id)
    {
        if (head == nullptr)
            return false;

        if (head->data.customerID == id)
        {
            CustomerNode* temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        CustomerNode* current = head;

        while (current->next != nullptr &&
               current->next->data.customerID != id)
            current = current->next;

        if (current->next == nullptr)
            return false;

        CustomerNode* temp = current->next;
        current->next = temp->next;
        delete temp;
        return true;
    }
};

struct CustomerHashNode
{
    int customerID;
    CustomerNode* customerAddress;
    CustomerHashNode* next;
};

class CustomerHashTable
{
private:
    static const int SIZE = 10;
    CustomerHashNode* table[SIZE];

    int hashFunction(int id)
    {
        return (id % SIZE + SIZE) % SIZE;
    }

public:
    CustomerHashTable()
    {
        for (int i = 0; i < SIZE; i++)
            table[i] = nullptr;
    }

    ~CustomerHashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            while (table[i] != nullptr)
            {
                CustomerHashNode* temp = table[i];
                table[i] = table[i]->next;
                delete temp;
            }
        }
    }

    void insert(int id, CustomerNode* address)
    {
        int index = hashFunction(id);
        CustomerHashNode* newNode = new CustomerHashNode;
        newNode->customerID = id;
        newNode->customerAddress = address;
        newNode->next = table[index];
        table[index] = newNode;
    }

    CustomerNode* search(int id)
    {
        int index = hashFunction(id);
        CustomerHashNode* temp = table[index];

        while (temp != nullptr)
        {
            if (temp->customerID == id)
                return temp->customerAddress;
            temp = temp->next;
        }

        return nullptr;
    }

    void remove(int id)
    {
        int index = hashFunction(id);
        CustomerHashNode* current = table[index];
        CustomerHashNode* previous = nullptr;

        while (current != nullptr)
        {
            if (current->customerID == id)
            {
                if (previous == nullptr)
                    table[index] = current->next;
                else
                    previous->next = current->next;

                delete current;
                return;
            }

            previous = current;
            current = current->next;
        }
    }
};

// =====================================================
// BOOKING RECORDS: SINGLY LINKED LIST
// =====================================================

struct Booking
{
    int bookingID;
    int customerID;
    int tourID;
    int numberOfSeats;
    string bookingDate;
    string status;
};

struct BookingRecordNode
{
    Booking data;
    BookingRecordNode* next;
};

void displayBooking(Booking b)
{
    cout << "\nBooking ID: " << b.bookingID;
    cout << "\nCustomer ID: " << b.customerID;
    cout << "\nTour ID: " << b.tourID;
    cout << "\nSeats: " << b.numberOfSeats;
    cout << "\nDate: " << b.bookingDate;
    cout << "\nStatus: " << b.status;
    cout << "\n----------------------------\n";
}

class BookingList
{
private:
    BookingRecordNode* head;
    BookingRecordNode* tail;
    int nextBookingID;

public:
    BookingList()
    {
        head = nullptr;
        tail = nullptr;
        nextBookingID = 5001;
    }

    ~BookingList()
    {
        while (head != nullptr)
        {
            BookingRecordNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    BookingRecordNode* insert(Booking b)
    {
        b.bookingID = nextBookingID++;
        BookingRecordNode* newNode = new BookingRecordNode;
        newNode->data = b;
        newNode->next = nullptr;

        if (head == nullptr)
            head = tail = newNode;
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
        return newNode;
    }

    int countBookings()
    {
        int count = 0;
        BookingRecordNode* temp = head;

        while (temp != nullptr)
        {
            count++;
            temp = temp->next;
        }
        return count;
    }

    int countStatus(string status)
    {
        int count = 0;
        BookingRecordNode* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.status == status)
                count++;
            temp = temp->next;
        }
        return count;
    }

    void displayAll()
    {
        if (head == nullptr)
            cout << "No bookings found.\n";

        BookingRecordNode* temp = head;
        while (temp != nullptr)
        {
            displayBooking(temp->data);
            temp = temp->next;
        }
    }

    void displayCustomerBookings(int customerID)
    {
        BookingRecordNode* temp = head;
        bool found = false;

        while (temp != nullptr)
        {
            if (temp->data.customerID == customerID)
            {
                displayBooking(temp->data);
                found = true;
            }
            temp = temp->next;
        }

        if (found == false)
            cout << "No bookings found for this customer.\n";
    }

    bool hasCustomer(int id)
    {
        BookingRecordNode* temp = head;
        while (temp != nullptr)
        {
            if (temp->data.customerID == id)
                return true;
            temp = temp->next;
        }
        return false;
    }

    bool hasTour(int id)
    {
        BookingRecordNode* temp = head;
        while (temp != nullptr)
        {
            if (temp->data.tourID == id)
                return true;
            temp = temp->next;
        }
        return false;
    }
};

// Public registration and admin registration share this function.
void registerCustomer(CustomerList& customers, CustomerHashTable& customerHash)
{
    Customer c;

    cout << "Enter name: ";
    getline(cin, c.name);
    cout << "Enter email: ";
    getline(cin, c.email);
    cout << "Enter phone: ";
    getline(cin, c.phone);
    cout << "Enter password: ";
    getline(cin, c.password);

    if (c.name.empty() || c.email.empty() ||
        c.phone.empty() || c.password.empty())
    {
        cout << "All fields are required.\n";
        return;
    }

    c.customerID = customers.generateID();

    CustomerNode* newCustomer = customers.insertAtEnd(c);
    customerHash.insert(c.customerID, newCustomer);

    cout << "\nCustomer registered successfully!\n";
    cout << "Your Customer ID is: " << c.customerID << endl;
}

void customerManagement(CustomerList& customers,
                        CustomerHashTable& customerHash, BookingList& bookings)
{
    int choice;

    do
    {
        cout << "\n========== CUSTOMER MANAGEMENT ==========\n"
             << "1. Register Customer\n"
             << "2. Display Customers\n"
             << "3. Search Customer\n"
             << "4. Update Customer\n"
             << "5. Delete Customer\n"
             << "0. Back\n"
             << "Enter choice: ";

        choice = readInt("");

        switch (choice)
        {
        case 1:
            registerCustomer(customers, customerHash);
            break;
        case 2:
            customers.display();
            break;

        case 3:
        {
            int id;
            id = readInt("Enter Customer ID: ");

            CustomerNode* result = customerHash.search(id);
            if (result != nullptr)
            {
                cout << "\nCustomer Found!\n"
                     << "ID: " << result->data.customerID
                     << "\nName: " << result->data.name
                     << "\nEmail: " << result->data.email
                     << "\nPhone: " << result->data.phone << "\n";
            }
            else
                cout << "Customer not found.\n";
            break;
        }
        case 4:
        {
            int id;
            id = readInt("Enter Customer ID: ");

            if (!customers.update(id))
                cout << "Customer not found.\n";
            break;
        }
        case 5:
        {
            int id;
            id = readInt("Enter Customer ID: ");

            if (customerHash.search(id) == nullptr)
            {
                cout << "Customer not found.\n";
                break;
            }

            if (bookings.hasCustomer(id))
            {
                cout << "Cannot delete customer: booking records exist.\n";
                break;
            }

            // Remove the hash entry before deleting the linked-list node.
            customerHash.remove(id);
            customers.deleteCustomer(id);
            cout << "Customer deleted successfully.\n";
            break;
        }
        case 0:
            cout << "Returning to previous menu...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// DESTINATION MANAGEMENT: AVL TREE
// ==========================================
struct Destination
{
    int destinationID;
    string destinationName;
    string description;
};
struct AVLNode
{
    Destination data;
    AVLNode* left;
    AVLNode* right;
    int height;
};
class DestinationAVL
{
private:
    AVLNode* root;
    int nextDestinationID;
    int height(AVLNode* node)
    {
        if (node == nullptr)
            return 0;
        return node->height;
    }
    int balance(AVLNode* node)
    {
        if (node == nullptr)
            return 0;
        return height(node->left) - height(node->right);
    }
    void updateHeight(AVLNode* node)
    {
        int leftHeight = height(node->left);
        int rightHeight = height(node->right);

        if (leftHeight > rightHeight)
            node->height = 1 + leftHeight;
        else
            node->height = 1 + rightHeight;
    }
    AVLNode* rightRotate(AVLNode* y)
    {
        AVLNode* x = y->left;
        y->left = x->right;
        x->right = y;
        updateHeight(y);
        updateHeight(x);
        return x;
    }
    AVLNode* leftRotate(AVLNode* x)
    {
        AVLNode* y = x->right;
        x->right = y->left;
        y->left = x;
        updateHeight(x);
        updateHeight(y);
        return y;
    }
    AVLNode* rebalance(AVLNode* node)
    {
        updateHeight(node);
        // Left-heavy: LL or LR case.
        if (balance(node) > 1)
        {
            if (balance(node->left) < 0)
                node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        // Right-heavy: RR or RL case.
        if (balance(node) < -1)
        {
            if (balance(node->right) > 0)
                node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }
    AVLNode* insert(AVLNode* node, Destination d)
    {
        if (node == nullptr)
        {
            AVLNode* newNode = new AVLNode;
            newNode->data = d;
            newNode->left = nullptr;
            newNode->right = nullptr;
            newNode->height = 1;
            return newNode;
        }
        if (d.destinationID < node->data.destinationID)
            node->left = insert(node->left, d);
        else if (d.destinationID > node->data.destinationID)
            node->right = insert(node->right, d);
        else
            return node;
        return rebalance(node);
    }
    AVLNode* remove(AVLNode* node, int id)
    {
        if (node == nullptr)
            return nullptr;
        if (id < node->data.destinationID)
            node->left = remove(node->left, id);
        else if (id > node->data.destinationID)
            node->right = remove(node->right, id);
        else
        {
            if (node->left == nullptr || node->right == nullptr)
            {
                AVLNode* child = node->left;
                if (child == nullptr)
                    child = node->right;
                delete node;
                return child;
            }
            AVLNode* successor = node->right;
            while (successor->left != nullptr)
                successor = successor->left;
            node->data = successor->data;
            node->right = remove(node->right, successor->data.destinationID);
        }
        return rebalance(node);
    }
    void inorder(AVLNode* node, bool brief)
    {
        if (node == nullptr)
            return;
        inorder(node->left, brief);
        cout << node->data.destinationID << " - " << node->data.destinationName << "\n";
        if (brief == false)
            cout << "Description: " << node->data.description << "\n";
        inorder(node->right, brief);
    }
    void destroy(AVLNode* node)
    {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }
public:
    DestinationAVL()
    {
        root = nullptr;
        nextDestinationID = 2001;
    }

    ~DestinationAVL()
    {
        destroy(root);
    }
    bool empty()
    {
        return root == nullptr;
    }
    int addDestination(string name, string description)
    {
        Destination d;
        d.destinationID = nextDestinationID++;
        d.destinationName = name;
        d.description = description;
        root = insert(root, d);
        return d.destinationID;
    }
    AVLNode* searchDestination(int id)
    {
        AVLNode* current = root;
        while (current != nullptr)
        {
            if (current->data.destinationID == id)
                return current;
            if (id < current->data.destinationID)
                current = current->left;
            else
                current = current->right;
        }
        return current;
    }
    void displayDestinations(bool brief = false)
    {
        if (root == nullptr)
            cout << "No destinations registered.\n";
        else
            inorder(root, brief);
    }
    void removeDestination(int id)
    {
        root = remove(root, id);
    }
};

// ==========================================

// =====================================================
// TOUR MANAGEMENT: DOUBLY LINKED LIST + PRICE BST
// =====================================================

struct Tour
{
    int tourID;
    string tourName;
    int destinationID;
    int duration;
    double price;
    int totalSeats;
    int availableSeats;
    string description;
};

struct TourNode
{
    Tour data;
    TourNode* next;
    TourNode* prev;
};

class TourList
{
private:
    TourNode* head;
    TourNode* tail;

public:
    TourList()
    {
        head = nullptr;
        tail = nullptr;
    }

    ~TourList()
    {
        while (head != nullptr)
        {
            TourNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    int countTours()
    {
        int count = 0;
        TourNode* temp = head;

        while (temp != nullptr)
        {
            count++;
            temp = temp->next;
        }
        return count;
    }

    TourNode* insertAtEnd(Tour tour)
    {
        TourNode* newNode = new TourNode;
        newNode->data = tour;
        newNode->next = nullptr;
        newNode->prev = tail;

        if (head == nullptr)
            head = tail = newNode;
        else
        {
            tail->next = newNode;
            tail = newNode;
        }

        return newNode;
    }

    TourNode* searchTour(int id)
    {
        TourNode* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.tourID == id)
                return temp;
            temp = temp->next;
        }

        return nullptr;
    }

    void displayForward(DestinationAVL& destinations, bool availableOnly = false)
    {
        if (head == nullptr)
        {
            cout << "\nNo tours available.\n";
            return;
        }

        cout << "\n========== AVAILABLE TOURS ==========\n";
        TourNode* temp = head;
        bool found = false;

        while (temp != nullptr)
        {
            if (availableOnly && temp->data.availableSeats == 0)
            {
                temp = temp->next;
                continue;
            }

            found = true;
            AVLNode* destination = destinations.searchDestination(temp->data.destinationID);
            cout << "\nTour ID: " << temp->data.tourID
                 << "\nName: " << temp->data.tourName;
            if (destination != nullptr)
                cout << "\nDestination: " << destination->data.destinationName;
            cout << "\nDestination ID: " << temp->data.destinationID
                 << "\nDuration: " << temp->data.duration << " days"
                 << "\nPrice: Rs. " << temp->data.price
                 << "\nAvailable Seats: " << temp->data.availableSeats
                 << "\nDescription: " << temp->data.description
                 << "\n------------------------------------\n";
            temp = temp->next;
        }

        if (found == false)
            cout << "No tours with available seats.\n";
    }

    void displayBackward()
    {
        if (tail == nullptr)
        {
            cout << "\nNo tours available.\n";
            return;
        }

        cout << "\n========== TOURS IN REVERSE ORDER ==========\n";
        TourNode* temp = tail;

        while (temp != nullptr)
        {
            cout << "\nTour ID: " << temp->data.tourID
                 << "\nName: " << temp->data.tourName
                 << "\nPrice: Rs. " << temp->data.price << "\n";
            temp = temp->prev;
        }
    }

    bool referencesDestination(int id)
    {
        TourNode* temp = head;

        while (temp != nullptr)
        {
            if (temp->data.destinationID == id)
                return true;
            temp = temp->next;
        }

        return false;
    }

    bool updateTour(int id, Tour updatedTour)
    {
        TourNode* temp = searchTour(id);

        if (temp == nullptr)
            return false;

        int bookedSeats =
            temp->data.totalSeats - temp->data.availableSeats;

        if (updatedTour.totalSeats < bookedSeats)
            return false;

        Tour replacement = updatedTour;
        replacement.tourID = id;
        replacement.availableSeats =
            replacement.totalSeats - bookedSeats;

        temp->data = replacement;
        return true;
    }

    bool deleteTour(int id)
    {
        TourNode* temp = searchTour(id);

        if (temp == nullptr)
            return false;

        if (temp->prev != nullptr)
            temp->prev->next = temp->next;
        else
            head = temp->next;

        if (temp->next != nullptr)
            temp->next->prev = temp->prev;
        else
            tail = temp->prev;

        delete temp;
        return true;
    }
};

struct TourBSTNode
{
    double price;
    int tourID;
    TourBSTNode* left;
    TourBSTNode* right;
};

class TourBST
{
private:
    TourBSTNode* root;

    bool comesBefore(double price, int id, TourBSTNode* node)
    {
        return price < node->price ||
               (price == node->price && id < node->tourID);
    }

    TourBSTNode* insert(TourBSTNode* node, double price, int id)
    {
        if (node == nullptr)
        {
            TourBSTNode* newNode = new TourBSTNode;
            newNode->price = price;
            newNode->tourID = id;
            newNode->left = nullptr;
            newNode->right = nullptr;
            return newNode;
        }

        if (comesBefore(price, id, node))
            node->left = insert(node->left, price, id);
        else
            node->right = insert(node->right, price, id);

        return node;
    }

    TourBSTNode* findMin(TourBSTNode* node)
    {
        while (node != nullptr && node->left != nullptr)
            node = node->left;
        return node;
    }

    TourBSTNode* remove(TourBSTNode* node, double price, int id)
    {
        if (node == nullptr)
            return nullptr;

        if (price < node->price ||
            (price == node->price && id < node->tourID))
            node->left = remove(node->left, price, id);
        else if (price > node->price ||
                 (price == node->price && id > node->tourID))
            node->right = remove(node->right, price, id);
        else
        {
            if (node->left == nullptr)
            {
                TourBSTNode* replacement = node->right;
                delete node;
                return replacement;
            }

            if (node->right == nullptr)
            {
                TourBSTNode* replacement = node->left;
                delete node;
                return replacement;
            }

            TourBSTNode* successor = findMin(node->right);
            node->price = successor->price;
            node->tourID = successor->tourID;
            node->right = remove(node->right,
                                 successor->price,
                                 successor->tourID);
        }

        return node;
    }

    void inorder(TourBSTNode* node)
    {
        if (node == nullptr)
            return;

        inorder(node->left);
        cout << "\nTour ID: " << node->tourID
             << " | Price: Rs. " << node->price;
        inorder(node->right);
    }

    void rangeSearch(TourBSTNode* node, double minimum,
                     double maximum, bool& found)
    {
        if (node == nullptr)
            return;

        if (node->price >= minimum)
            rangeSearch(node->left, minimum, maximum, found);

        if (node->price >= minimum && node->price <= maximum)
        {
            cout << "\nTour ID: " << node->tourID
                 << " | Price: Rs. " << node->price;
            found = true;
        }

        if (node->price <= maximum)
            rangeSearch(node->right, minimum, maximum, found);
    }

    void destroy(TourBSTNode* node)
    {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    TourBST()
    {
        root = nullptr;
    }

    ~TourBST()
    {
        destroy(root);
    }

    void insertTour(double price, int id)
    {
        root = insert(root, price, id);
    }

    void removeTour(double price, int id)
    {
        root = remove(root, price, id);
    }

    void displaySorted()
    {
        if (root == nullptr)
        {
            cout << "\nNo tours in price index.\n";
            return;
        }

        cout << "\n========== TOURS SORTED BY PRICE ==========\n";
        inorder(root);
        cout << "\n";
    }

    void findCheapest()
    {
        TourBSTNode* result = findMin(root);

        if (result == nullptr)
        {
            cout << "\nNo tours available.\n";
            return;
        }

        cout << "\nCheapest Tour ID: " << result->tourID
             << "\nPrice: Rs. " << result->price << "\n";
    }

    void findMostExpensive()
    {
        TourBSTNode* temp = root;

        if (temp == nullptr)
        {
            cout << "\nNo tours available.\n";
            return;
        }

        while (temp->right != nullptr)
            temp = temp->right;

        cout << "\nMost Expensive Tour ID: " << temp->tourID
             << "\nPrice: Rs. " << temp->price << "\n";
    }

    void searchRange(double minimum, double maximum)
    {
        if (minimum > maximum)
        {
            cout << "\nInvalid price range: minimum exceeds maximum.\n";
            return;
        }

        bool found = false;
        rangeSearch(root, minimum, maximum, found);

        if (!found)
            cout << "\nNo tours found in this price range.\n";
        else
            cout << "\n";
    }
};

class TourManagement
{
private:
    TourList tourList;
    TourBST tourBST;
    int nextTourID;

public:
    TourManagement()
    {
        nextTourID = 4001;
    }

    int countTours()
    {
        return tourList.countTours();
    }

    TourNode* findTour(int id)
    {
        return tourList.searchTour(id);
    }

    bool referencesDestination(int id)
    {
        return tourList.referencesDestination(id);
    }

    void addTour(Tour tour, DestinationAVL& destinations)
    {
        if (destinations.searchDestination(tour.destinationID) == nullptr)
        {
            cout << "Destination does not exist.\n";
            return;
        }

        if (tour.tourName.empty() || tour.duration <= 0 ||
            tour.price <= 0 || tour.totalSeats <= 0)
        {
            cout << "Invalid tour information.\n";
            return;
        }

        tour.tourID = nextTourID++;
        tour.availableSeats = tour.totalSeats;
        tourList.insertAtEnd(tour);
        tourBST.insertTour(tour.price, tour.tourID);

        cout << "Tour added successfully!\n";
        cout << "Tour ID: " << tour.tourID << endl;
    }

    void displayTours(DestinationAVL& destinations)
    {
        tourList.displayForward(destinations);
    }

    void displayAvailableTours(DestinationAVL& destinations)
    {
        tourList.displayForward(destinations, true);
    }

    void displayReverse()
    {
        tourList.displayBackward();
    }

    void displayByPrice()
    {
        tourBST.displaySorted();
    }

    void searchTour(int id, DestinationAVL& destinations)
    {
        TourNode* result = tourList.searchTour(id);

        if (result == nullptr)
        {
            cout << "\nTour not found.\n";
            return;
        }

        AVLNode* destination = destinations.searchDestination(result->data.destinationID);
        if (destination != nullptr)
            cout << "\nDestination: " << destination->data.destinationName;

        cout << "\nTour Found!"
             << "\nTour ID: " << result->data.tourID
             << "\nName: " << result->data.tourName
             << "\nDestination ID: " << result->data.destinationID
             << "\nDuration: " << result->data.duration << " days"
             << "\nPrice: Rs. " << result->data.price
             << "\nAvailable Seats: " << result->data.availableSeats
             << "\nDescription: " << result->data.description << "\n";
    }

    void updateTour(int id, DestinationAVL& destinations)
    {
        TourNode* existing = tourList.searchTour(id);

        if (existing == nullptr)
        {
            cout << "\nTour not found.\n";
            return;
        }

        double oldPrice = existing->data.price;
        Tour updated;

        updated.tourID = id;

        cout << "Enter new tour name: ";
        getline(cin, updated.tourName);

        cout << "\nAvailable destinations:\n";
        destinations.displayDestinations(true);
        updated.destinationID = readInt("Select Destination ID: ");
        if (destinations.searchDestination(updated.destinationID) == nullptr)
        {
            cout << "Destination does not exist.\n";
            return;
        }

        updated.duration = readInt("Enter duration in days: ");

        updated.price = readPrice("Enter price: ");

        updated.totalSeats = readInt("Enter total seats: ");

        cout << "Enter description: ";
        getline(cin, updated.description);

        if (updated.tourName.empty() || updated.duration <= 0 ||
            updated.price <= 0 || updated.totalSeats <= 0)
        {
            cout << "\nInvalid tour information.\n";
            return;
        }

        updated.availableSeats = 0;
        if (!tourList.updateTour(id, updated))
        {
            cout << "\nCannot set total seats below the number "
                 << "of already booked seats.\n";
            return;
        }

        tourBST.removeTour(oldPrice, id);
        tourBST.insertTour(updated.price, id);

        cout << "\nTour updated successfully.\n";
    }

    void deleteTour(int id)
    {
        TourNode* existing = tourList.searchTour(id);

        if (existing == nullptr)
        {
            cout << "\nTour not found.\n";
            return;
        }

        double oldPrice = existing->data.price;

        tourBST.removeTour(oldPrice, id);
        tourList.deleteTour(id);

        cout << "\nTour deleted successfully.\n";
    }

    void priceRange()
    {
        double minimum, maximum;

        minimum = readPrice("Enter minimum price: ");

        maximum = readPrice("Enter maximum price: ");

        tourBST.searchRange(minimum, maximum);
    }

    void cheapest()
    {
        tourBST.findCheapest();
    }

    void expensive()
    {
        tourBST.findMostExpensive();
    }
};

// =====================================================
// SCHEDULE MANAGEMENT: CIRCULAR LINKED LIST
// =====================================================

struct Schedule
{
    int scheduleID;
    int tourID;
    string departureDate;
    string returnDate;
};

struct ScheduleNode
{
    Schedule data;
    ScheduleNode* next;
};

void displaySchedule(Schedule s)
{
    cout << "\nSchedule ID: " << s.scheduleID;
    cout << "\nTour ID: " << s.tourID;
    cout << "\nDeparture Date: " << s.departureDate;
    cout << "\nReturn Date: " << s.returnDate;
    cout << "\n----------------------------\n";
}

class ScheduleList
{
private:
    ScheduleNode* tail;
    int nextScheduleID;

public:
    ScheduleList()
    {
        tail = nullptr;
        nextScheduleID = 3001;
    }

    ~ScheduleList()
    {
        if (tail == nullptr)
            return;

        // Break the circle before freeing all the nodes.
        ScheduleNode* temp = tail->next;
        tail->next = nullptr;

        while (temp != nullptr)
        {
            ScheduleNode* next = temp->next;
            delete temp;
            temp = next;
        }
    }

    int countSchedules()
    {
        if (tail == nullptr)
            return 0;

        int count = 0;
        ScheduleNode* temp = tail->next;
        do
        {
            count++;
            temp = temp->next;
        } while (temp != tail->next);

        return count;
    }

    int insert(Schedule s)
    {
        s.scheduleID = nextScheduleID++;

        ScheduleNode* newNode = new ScheduleNode;
        newNode->data = s;

        if (tail == nullptr)
        {
            tail = newNode;
            newNode->next = newNode;
        }
        else
        {
            newNode->next = tail->next;
            tail->next = newNode;
            tail = newNode;
        }

        return s.scheduleID;
    }

    void display()
    {
        if (tail == nullptr)
        {
            cout << "No schedules available.\n";
            return;
        }

        ScheduleNode* temp = tail->next;

        // Stop when we reach the first node again.
        do
        {
            displaySchedule(temp->data);
            temp = temp->next;
        } while (temp != tail->next);
    }

    ScheduleNode* search(int id)
    {
        if (tail == nullptr)
            return nullptr;

        ScheduleNode* temp = tail->next;

        do
        {
            if (temp->data.scheduleID == id)
                return temp;

            temp = temp->next;
        } while (temp != tail->next);

        return nullptr;
    }

    bool hasTour(int tourID)
    {
        if (tail == nullptr)
            return false;

        ScheduleNode* temp = tail->next;

        do
        {
            if (temp->data.tourID == tourID)
                return true;

            temp = temp->next;
        } while (temp != tail->next);

        return false;
    }

    bool remove(int id)
    {
        if (tail == nullptr)
            return false;

        ScheduleNode* current = tail->next;
        ScheduleNode* previous = tail;

        do
        {
            if (current->data.scheduleID == id)
            {
                // Case 1: Only one node.
                if (current == tail && current == tail->next)
                {
                    tail = nullptr;
                }
                else
                {
                    // Case 2: First or middle node.
                    previous->next = current->next;

                    // Case 3: Last node.
                    if (current == tail)
                        tail = previous;
                }

                delete current;
                return true;
            }

            previous = current;
            current = current->next;

        } while (current != tail->next);

        return false;
    }
};

// Converts DD-MM-YYYY to a number in YYYYMMDD order for comparison.
// Returns 0 if the date is invalid.
int dateValue(string date)
{
    if (date.length() != 10 || date[2] != '-' || date[5] != '-')
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (i != 2 && i != 5)
        {
            if (date[i] < '0' || date[i] > '9')
                return 0;
        }
    }

    int day = (date[0] - '0') * 10 + (date[1] - '0');
    int month = (date[3] - '0') * 10 + (date[4] - '0');
    int year = 0;

    for (int i = 6; i < 10; i++)
        year = year * 10 + (date[i] - '0');

    if (year == 0 || month < 1 || month > 12 || day < 1)
        return 0;

    int maxDays = 31;
    if (month == 4 || month == 6 || month == 9 || month == 11)
        maxDays = 30;
    else if (month == 2)
    {
        maxDays = 28;
        if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
            maxDays = 29;
    }

    if (day > maxDays)
        return 0;

    return year * 10000 + month * 100 + day;
}

bool validScheduleDates(string departure, string returning)
{
    int start = dateValue(departure);
    int end = dateValue(returning);

    if (start == 0 || end == 0)
    {
        cout << "Invalid date. Use DD-MM-YYYY.\n";
        return false;
    }

    if (end < start)
    {
        cout << "Return date cannot be before departure date.\n";
        return false;
    }

    return true;
}

void tourManagementMenu(TourManagement& tours, DestinationAVL& destinations,
                        BookingList& bookings, ScheduleList& schedules)
{
    int choice;

    do
    {
        cout << "\n========== TOUR PACKAGE MANAGEMENT ==========\n"
             << "1. Add Tour\n"
             << "2. Display Tours (Forward)\n"
             << "3. Display Tours (Backward)\n"
             << "4. Search Tour\n"
             << "5. Update Tour\n"
             << "6. Delete Tour\n"
             << "7. Display Tours Sorted by Price\n"
             << "8. Find Cheapest Tour\n"
             << "9. Find Most Expensive Tour\n"
             << "10. Search Tours by Price Range\n"
             << "0. Back\n"
             << "Enter choice: ";

        choice = readInt("");

        switch (choice)
        {
        case 1:
        {
            if (destinations.empty())
            {
                cout << "Add a destination first using Destination Management.\n";
                break;
            }
            Tour t;
            t.tourID = 0;
            t.availableSeats = 0;

            cout << "Enter Tour Name: ";
            getline(cin, t.tourName);

            cout << "\nAvailable destinations:\n";
            destinations.displayDestinations(true);
            t.destinationID = readInt("Select Destination ID: ");
            if (destinations.searchDestination(t.destinationID) == nullptr)
            {
                cout << "Destination does not exist.\n";
                break;
            }

            t.duration = readInt("Enter Duration in Days: ");

            t.price = readPrice("Enter Price: ");

            t.totalSeats = readInt("Enter Total Seats: ");

            cout << "Enter Description: ";
            getline(cin, t.description);

            tours.addTour(t, destinations);
            break;
        }
        case 2:
            tours.displayTours(destinations);
            break;
        case 3:
            tours.displayReverse();
            break;
        case 4:
        {
            int id;
            id = readInt("Enter Tour ID: ");
            tours.searchTour(id, destinations);
            break;
        }
        case 5:
        {
            int id;
            id = readInt("Enter Tour ID to update: ");
            tours.updateTour(id, destinations);
            break;
        }
        case 6:
        {
            int id;
            id = readInt("Enter Tour ID to delete: ");
            if (bookings.hasTour(id))
            {
                cout << "Cannot delete tour: booking records exist.\n";
                break;
            }
            if (schedules.hasTour(id))
            {
                cout << "Cannot delete tour: schedules exist.\n";
                break;
            }
            tours.deleteTour(id);
            break;
        }
        case 7:
            tours.displayByPrice();
            break;
        case 8:
            tours.cheapest();
            break;
        case 9:
            tours.expensive();
            break;
        case 10:
            tours.priceRange();

            break;
        case 0:
            cout << "Returning to main menu...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// =====================================================
// ROUTE MANAGEMENT: WEIGHTED GRAPH (ADJACENCY LIST)
// =====================================================

struct EdgeNode
{
    int destinationID;
    int distance;
    EdgeNode* next;
};

struct Vertex
{
    int destinationID;
    EdgeNode* head;
};

class RouteGraph
{
private:
    static const int MAX = 100;
    Vertex vertices[MAX];
    int vertexCount;

    int findVertexIndex(int id)
    {
        for (int i = 0; i < vertexCount; i++)
        {
            if (vertices[i].destinationID == id)
                return i;
        }
        return -1;
    }

    EdgeNode* findEdge(int index, int destinationID)
    {
        EdgeNode* temp = vertices[index].head;

        while (temp != nullptr)
        {
            if (temp->destinationID == destinationID)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    void addEdgeOneWay(int index, int destinationID, int distance)
    {
        EdgeNode* newNode = new EdgeNode;
        newNode->destinationID = destinationID;
        newNode->distance = distance;
        newNode->next = vertices[index].head;
        vertices[index].head = newNode;
    }

    void removeEdgeOneWay(int index, int destinationID)
    {
        EdgeNode* current = vertices[index].head;
        EdgeNode* previous = nullptr;

        while (current != nullptr)
        {
            if (current->destinationID == destinationID)
            {
                if (previous == nullptr)
                    vertices[index].head = current->next;
                else
                    previous->next = current->next;

                delete current;
                return;
            }
            previous = current;
            current = current->next;
        }
    }

    void clearEdges(int index)
    {
        while (vertices[index].head != nullptr)
        {
            EdgeNode* temp = vertices[index].head;
            vertices[index].head = temp->next;
            delete temp;
        }
    }

    void printDestination(int id, DestinationAVL& destinations)
    {
        AVLNode* node = destinations.searchDestination(id);

        if (node != nullptr)
            cout << node->data.destinationName << " (" << id << ")";
        else
            cout << id;
    }

    void DFSHelper(int index, bool visited[], DestinationAVL& destinations)
    {
        visited[index] = true;
        printDestination(vertices[index].destinationID, destinations);
        cout << "  ";

        EdgeNode* temp = vertices[index].head;

        while (temp != nullptr)
        {
            int next = findVertexIndex(temp->destinationID);

            if (next != -1 && visited[next] == false)
                DFSHelper(next, visited, destinations);

            temp = temp->next;
        }
    }

public:
    RouteGraph()
    {
        vertexCount = 0;
    }

    ~RouteGraph()
    {
        for (int i = 0; i < vertexCount; i++)
            clearEdges(i);
    }

    int countDestinations()
    {
        return vertexCount;
    }

    int countRoutes()
    {
        int count = 0;

        for (int i = 0; i < vertexCount; i++)
        {
            EdgeNode* temp = vertices[i].head;
            while (temp != nullptr)
            {
                count++;
                temp = temp->next;
            }
        }

        // Each undirected route is stored twice.
        return count / 2;
    }

    bool isFull()
    {
        return vertexCount == MAX;
    }

    void addVertex(int id)
    {
        if (isFull() || findVertexIndex(id) != -1)
            return;

        vertices[vertexCount].destinationID = id;
        vertices[vertexCount].head = nullptr;
        vertexCount++;
    }

    void removeVertex(int id)
    {
        int index = findVertexIndex(id);

        if (index == -1)
            return;

        // Remove every edge connected to the deleted destination.
        for (int i = 0; i < vertexCount; i++)
        {
            if (i != index)
                removeEdgeOneWay(i, id);
        }

        clearEdges(index);

        // Move remaining vertices one position back.
        for (int i = index; i < vertexCount - 1; i++)
            vertices[i] = vertices[i + 1];

        vertexCount--;
    }

    void addRoute(int sourceID, int destinationID, int distance)
    {
        int source = findVertexIndex(sourceID);
        int destination = findVertexIndex(destinationID);

        if (source == -1 || destination == -1)
        {
            cout << "Destination not found.\n";
            return;
        }

        if (source == destination || distance <= 0)
        {
            cout << "Invalid route or distance.\n";
            return;
        }

        if (findEdge(source, destinationID) != nullptr)
        {
            cout << "Route already exists.\n";
            return;
        }

        // Undirected graph: store the route in both directions.
        addEdgeOneWay(source, destinationID, distance);
        addEdgeOneWay(destination, sourceID, distance);

        cout << "Route added successfully!\n";
    }

    void displayRoutes(DestinationAVL& destinations)
    {
        if (vertexCount == 0)
        {
            cout << "No destinations available.\n";
            return;
        }

        for (int i = 0; i < vertexCount; i++)
        {
            printDestination(vertices[i].destinationID, destinations);
            cout << ":\n";

            EdgeNode* temp = vertices[i].head;

            if (temp == nullptr)
                cout << "  No connected routes.\n";

            while (temp != nullptr)
            {
                cout << "  -> ";
                printDestination(temp->destinationID, destinations);
                cout << " | " << temp->distance << " km\n";
                temp = temp->next;
            }
        }
    }

    void searchRoute(int sourceID, int destinationID)
    {
        int source = findVertexIndex(sourceID);

        if (source == -1 || findVertexIndex(destinationID) == -1)
        {
            cout << "Destination not found.\n";
            return;
        }

        EdgeNode* edge = findEdge(source, destinationID);

        if (edge == nullptr)
            cout << "No direct route found.\n";
        else
            cout << "Direct route distance: " << edge->distance << " km\n";
    }

    void updateRoute(int sourceID, int destinationID, int distance)
    {
        int source = findVertexIndex(sourceID);
        int destination = findVertexIndex(destinationID);

        if (source == -1 || destination == -1)
        {
            cout << "Destination not found.\n";
            return;
        }

        EdgeNode* first = findEdge(source, destinationID);
        EdgeNode* second = findEdge(destination, sourceID);

        if (first == nullptr || second == nullptr)
        {
            cout << "Route not found.\n";
            return;
        }

        if (distance <= 0)
        {
            cout << "Invalid distance.\n";
            return;
        }

        first->distance = distance;
        second->distance = distance;
        cout << "Route updated successfully!\n";
    }

    void deleteRoute(int sourceID, int destinationID)
    {
        int source = findVertexIndex(sourceID);
        int destination = findVertexIndex(destinationID);

        if (source == -1 || destination == -1)
        {
            cout << "Destination not found.\n";
            return;
        }

        if (findEdge(source, destinationID) == nullptr)
        {
            cout << "Route not found.\n";
            return;
        }

        removeEdgeOneWay(source, destinationID);
        removeEdgeOneWay(destination, sourceID);
        cout << "Route deleted successfully!\n";
    }

    // BFS uses a queue to visit destinations level by level.
    void BFS(int startID, DestinationAVL& destinations)
    {
        int start = findVertexIndex(startID);

        if (start == -1)
        {
            cout << "Destination not found.\n";
            return;
        }

        bool visited[MAX];
        int queue[MAX];
        int front = 0;
        int rear = 0;

        for (int i = 0; i < vertexCount; i++)
            visited[i] = false;

        visited[start] = true;
        queue[rear++] = start;

        cout << "BFS: ";

        while (front < rear)
        {
            int current = queue[front++];
            printDestination(vertices[current].destinationID, destinations);
            cout << "  ";

            EdgeNode* temp = vertices[current].head;

            while (temp != nullptr)
            {
                int next = findVertexIndex(temp->destinationID);

                if (next != -1 && visited[next] == false)
                {
                    visited[next] = true;
                    queue[rear++] = next;
                }

                temp = temp->next;
            }
        }
        cout << endl;
    }

    // DFS uses recursion to explore a route before returning.
    void DFS(int startID, DestinationAVL& destinations)
    {
        int start = findVertexIndex(startID);

        if (start == -1)
        {
            cout << "Destination not found.\n";
            return;
        }

        bool visited[MAX];

        for (int i = 0; i < vertexCount; i++)
            visited[i] = false;

        cout << "DFS: ";
        DFSHelper(start, visited, destinations);
        cout << endl;
    }

    // Dijkstra finds the shortest weighted path.
    void dijkstra(int startID, int endID, DestinationAVL& destinations)
    {
        int start = findVertexIndex(startID);
        int end = findVertexIndex(endID);

        if (start == -1 || end == -1)
        {
            cout << "Destination not found.\n";
            return;
        }

        long long distance[MAX];
        bool visited[MAX];
        int previous[MAX];

        for (int i = 0; i < vertexCount; i++)
        {
            distance[i] = -1; // No known path yet.
            visited[i] = false;
            previous[i] = -1;
        }

        distance[start] = 0;

        for (int count = 0; count < vertexCount; count++)
        {
            int current = -1;

            // Find the nearest unvisited vertex.
            for (int i = 0; i < vertexCount; i++)
            {
                if (visited[i] == false && distance[i] != -1)
                {
                    if (current == -1 || distance[i] < distance[current])
                        current = i;
                }
            }

            if (current == -1)
                break;

            visited[current] = true;

            if (current == end)
                break;

            EdgeNode* temp = vertices[current].head;

            while (temp != nullptr)
            {
                int next = findVertexIndex(temp->destinationID);

                if (next != -1 && visited[next] == false)
                {
                    long long newDistance = distance[current] + temp->distance;

                    if (distance[next] == -1 || newDistance < distance[next])
                    {
                        distance[next] = newDistance;
                        previous[next] = current;
                    }
                }

                temp = temp->next;
            }
        }

        if (distance[end] == -1)
        {
            cout << "No route exists.\n";
            return;
        }

        cout << "Shortest distance: " << distance[end] << " km\n";

        // Follow previous vertices backward to reconstruct the route.
        int path[MAX];
        int pathCount = 0;
        int current = end;

        while (current != -1)
        {
            path[pathCount++] = current;
            current = previous[current];
        }

        cout << "Shortest route: ";

        for (int i = pathCount - 1; i >= 0; i--)
        {
            printDestination(vertices[path[i]].destinationID, destinations);
            if (i > 0)
                cout << " -> ";
        }
        cout << endl;
    }
};

void destinationManagement(DestinationAVL& destinations, TourManagement& tours,
                           RouteGraph& routes)
{
    while (true)
    {
        cout << "\n========== DESTINATION MANAGEMENT ==========\n"
             << "1. Add Destination\n2. Display Destinations\n3. Search Destination\n"
             << "4. Update Destination\n5. Delete Destination\n0. Back\n";
        int choice = readInt("Enter choice: ");
        if (choice == 0)
            return;
        if (choice == 1)
        {
            string name = readText("Enter Destination Name: ");
            string description = readText("Enter Description: ");
            if (name.empty())
            {
                cout << "Destination name cannot be empty.\n";
                continue;
            }
            if (routes.isFull())
            {
                cout << "Maximum of 100 destinations reached.\n";
                continue;
            }

            int id = destinations.addDestination(name, description);
            routes.addVertex(id);
            cout << "Destination added successfully!\nDestination ID: " << id << "\n";
        }
        else if (choice == 2)
            destinations.displayDestinations();
        else if (choice >= 3 && choice <= 5)
        {
            int id = readInt("Enter Destination ID: ");
            AVLNode* current = destinations.searchDestination(id);
            if (current == nullptr)
            {
                cout << "Destination not found.\n";
                continue;
            }
            if (choice == 3)
                cout << current->data.destinationID << " - " << current->data.destinationName
                     << "\nDescription: " << current->data.description << "\n";
            else if (choice == 4)
            {
                string name = readText("Enter new Destination Name: ");
                string description = readText("Enter new Description: ");
                if (name.empty())
                {
                    cout << "Destination name cannot be empty.\n";
                    continue;
                }
                current->data.destinationName = name;
                current->data.description = description;
                cout << "Destination updated successfully!\n";
            }
            else
            {
                if (tours.referencesDestination(id))
                {
                    cout << "Cannot delete destination: existing tours use this destination.\n";
                    continue;
                }
                routes.removeVertex(id);
                destinations.removeDestination(id);
                cout << "Destination deleted successfully!\n";
            }
        }
        else
            cout << "Invalid choice.\n";
    }
}


// =====================================================
// PENDING BOOKINGS: QUEUE (FIFO)
// =====================================================

struct QueueNode
{
    BookingRecordNode* booking;
    QueueNode* next;
};

class BookingQueue
{
private:
    QueueNode* front;
    QueueNode* rear;

public:
    BookingQueue()
    {
        front = nullptr;
        rear = nullptr;
    }

    ~BookingQueue()
    {
        while (front != nullptr)
            dequeue();
    }

    void enqueue(BookingRecordNode* booking)
    {
        QueueNode* newNode = new QueueNode;
        newNode->booking = booking;
        newNode->next = nullptr;

        if (rear == nullptr)
            front = rear = newNode;
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
    }

    BookingRecordNode* peek()
    {
        if (front == nullptr)
            return nullptr;
        return front->booking;
    }

    BookingRecordNode* dequeue()
    {
        if (front == nullptr)
            return nullptr;

        QueueNode* temp = front;
        BookingRecordNode* booking = temp->booking;
        front = front->next;

        if (front == nullptr)
            rear = nullptr;

        delete temp;
        return booking;
    }

    void remove(BookingRecordNode* booking)
    {
        QueueNode* current = front;
        QueueNode* previous = nullptr;

        while (current != nullptr)
        {
            if (current->booking == booking)
            {
                if (previous == nullptr)
                    front = current->next;
                else
                    previous->next = current->next;

                if (current == rear)
                    rear = previous;

                delete current;
                return;
            }
            previous = current;
            current = current->next;
        }
    }

    void display()
    {
        if (front == nullptr)
            cout << "No pending bookings.\n";

        QueueNode* temp = front;
        while (temp != nullptr)
        {
            displayBooking(temp->booking->data);
            temp = temp->next;
        }
    }
};

// =====================================================
// CANCELLED BOOKINGS: STACK (LIFO)
// =====================================================

struct StackNode
{
    BookingRecordNode* booking;
    StackNode* next;
};

class BookingStack
{
private:
    StackNode* top;

public:
    BookingStack()
    {
        top = nullptr;
    }

    ~BookingStack()
    {
        while (top != nullptr)
            pop();
    }

    void push(BookingRecordNode* booking)
    {
        StackNode* newNode = new StackNode;
        newNode->booking = booking;
        newNode->next = top;
        top = newNode;
    }

    BookingRecordNode* pop()
    {
        if (top == nullptr)
            return nullptr;

        StackNode* temp = top;
        BookingRecordNode* booking = temp->booking;
        top = top->next;
        delete temp;
        return booking;
    }

    void display()
    {
        if (top == nullptr)
            cout << "No cancelled bookings.\n";

        StackNode* temp = top;
        while (temp != nullptr)
        {
            displayBooking(temp->booking->data);
            temp = temp->next;
        }
    }
};

// =====================================================
// BOOKING HASH TABLE (SEPARATE CHAINING)
// =====================================================

struct BookingHashNode
{
    int bookingID;
    BookingRecordNode* bookingAddress;
    BookingHashNode* next;
};

class BookingHashTable
{
private:
    static const int SIZE = 10;
    BookingHashNode* table[SIZE];

    int hashFunction(int id)
    {
        return id % SIZE;
    }

public:
    BookingHashTable()
    {
        for (int i = 0; i < SIZE; i++)
            table[i] = nullptr;
    }

    ~BookingHashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            while (table[i] != nullptr)
            {
                BookingHashNode* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }

    void insert(BookingRecordNode* booking)
    {
        int index = hashFunction(booking->data.bookingID);

        BookingHashNode* newNode = new BookingHashNode;
        newNode->bookingID = booking->data.bookingID;
        newNode->bookingAddress = booking;
        newNode->next = table[index];
        table[index] = newNode;
    }

    BookingRecordNode* search(int id)
    {
        if (id <= 0)
            return nullptr;

        int index = hashFunction(id);
        BookingHashNode* temp = table[index];

        while (temp != nullptr)
        {
            if (temp->bookingID == id)
                return temp->bookingAddress;
            temp = temp->next;
        }
        return nullptr;
    }
};

// =====================================================
// BOOKING MANAGEMENT
// =====================================================

void createBooking(BookingList& bookings, BookingQueue& queue,
                   BookingHashTable& hash, CustomerHashTable& customers,
                   TourManagement& tours, DestinationAVL& destinations,
                   int customerID)
{
    Booking b;
    b.customerID = customerID;

    if (customers.search(b.customerID) == nullptr)
    {
        cout << "Customer not found.\n";
        return;
    }

    tours.displayTours(destinations);
    b.tourID = readInt("Select Tour ID: ");
    TourNode* tour = tours.findTour(b.tourID);

    if (tour == nullptr)
    {
        cout << "Tour not found.\n";
        return;
    }

    b.numberOfSeats = readInt("Enter number of seats: ");

    if (b.numberOfSeats <= 0 ||
        b.numberOfSeats > tour->data.availableSeats)
    {
        cout << "Invalid number of seats or insufficient seats.\n";
        return;
    }

    b.bookingDate = readText("Enter booking date (DD-MM-YYYY): ");
    if (b.bookingDate.empty())
    {
        cout << "Booking date cannot be empty.\n";
        return;
    }

    b.status = "Pending";
    b.bookingID = 0;

    BookingRecordNode* newBooking = bookings.insert(b);
    queue.enqueue(newBooking);
    hash.insert(newBooking);

    cout << "Booking request submitted!\n";
    cout << "Booking ID: " << newBooking->data.bookingID << endl;
    cout << "Status: Pending\n";
}

void processBooking(BookingQueue& queue, TourManagement& tours)
{
    BookingRecordNode* booking = queue.peek();

    if (booking == nullptr)
    {
        cout << "No pending bookings.\n";
        return;
    }

    displayBooking(booking->data);
    cout << "1. Confirm\n2. Reject\n0. Back\n";
    int choice = readInt("Enter choice: ");

    if (choice == 0)
        return;

    if (choice != 1 && choice != 2)
    {
        cout << "Invalid choice.\n";
        return;
    }

    // Process the first request in the queue.
    queue.dequeue();

    TourNode* tour = tours.findTour(booking->data.tourID);

    if (choice == 1 && tour != nullptr &&
        tour->data.availableSeats >= booking->data.numberOfSeats)
    {
        tour->data.availableSeats -= booking->data.numberOfSeats;
        booking->data.status = "Confirmed";
        cout << "Booking confirmed.\n";
    }
    else
    {
        booking->data.status = "Rejected";
        cout << "Booking rejected.\n";
    }
}

void cancelBooking(BookingQueue& queue, BookingStack& stack,
                   BookingHashTable& hash, TourManagement& tours, int customerID)
{
    int id = readInt("Enter Booking ID: ");
    BookingRecordNode* booking = hash.search(id);

    if (booking == nullptr || booking->data.customerID != customerID)
    {
        cout << "Booking not found for this customer.\n";
        return;
    }

    if (booking->data.status == "Pending")
        queue.remove(booking);
    else if (booking->data.status == "Confirmed")
    {
        TourNode* tour = tours.findTour(booking->data.tourID);

        if (tour != nullptr)
            tour->data.availableSeats += booking->data.numberOfSeats;
    }
    else
    {
        cout << "This booking cannot be cancelled.\n";
        return;
    }

    booking->data.status = "Cancelled";
    stack.push(booking);
    cout << "Booking cancelled successfully!\n";
}

void bookingManagement(BookingList& bookings, BookingQueue& queue,
                       BookingStack& stack, BookingHashTable& hash,
                       CustomerHashTable& customers, TourManagement& tours,
                       DestinationAVL& destinations)
{
    int choice;

    do
    {
        cout << "\n========== BOOKING MANAGEMENT ==========\n";
        cout << "1. Create Booking\n";
        cout << "2. View Pending Bookings\n";
        cout << "3. Process Next Booking\n";
        cout << "4. Cancel Booking\n";
        cout << "5. View All Bookings\n";
        cout << "6. Search Booking\n";
        cout << "7. View Cancelled Bookings\n";
        cout << "8. View Customer Bookings\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
        {
            int id = readInt("Enter Customer ID: ");
            createBooking(bookings, queue, hash, customers, tours, destinations, id);
            break;
        }
        case 2:
            queue.display();
            break;
        case 3:
            processBooking(queue, tours);
            break;
        case 4:
        {
            int id = readInt("Enter Customer ID: ");
            cancelBooking(queue, stack, hash, tours, id);
            break;
        }
        case 5:
            bookings.displayAll();
            break;
        case 6:
        {
            int id = readInt("Enter Booking ID: ");
            BookingRecordNode* result = hash.search(id);
            if (result == nullptr)
                cout << "Booking not found.\n";
            else
                displayBooking(result->data);
            break;
        }
        case 7:
            stack.display();
            break;
        case 8:
        {
            int id = readInt("Enter Customer ID: ");
            bookings.displayCustomerBookings(id);
            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void scheduleManagement(ScheduleList& schedules, TourManagement& tours,
                        DestinationAVL& destinations)
{
    int choice;

    do
    {
        cout << "\n========== SCHEDULE MANAGEMENT ==========\n";
        cout << "1. Add Schedule\n";
        cout << "2. Display Schedules\n";
        cout << "3. Search Schedule\n";
        cout << "4. Update Schedule\n";
        cout << "5. Delete Schedule\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
        {
            tours.displayTours(destinations);

            Schedule s;
            s.scheduleID = 0;
            s.tourID = readInt("Select Tour ID: ");

            if (tours.findTour(s.tourID) == nullptr)
            {
                cout << "Tour not found.\n";
                break;
            }

            s.departureDate = readText("Enter Departure Date (DD-MM-YYYY): ");
            s.returnDate = readText("Enter Return Date (DD-MM-YYYY): ");

            if (validScheduleDates(s.departureDate, s.returnDate) == false)
                break;

            int id = schedules.insert(s);
            cout << "Schedule added successfully!\n";
            cout << "Schedule ID: " << id << endl;
            break;
        }
        case 2:
            schedules.display();
            break;
        case 3:
        {
            int id = readInt("Enter Schedule ID: ");
            ScheduleNode* result = schedules.search(id);

            if (result == nullptr)
                cout << "Schedule not found.\n";
            else
                displaySchedule(result->data);

            break;
        }
        case 4:
        {
            int id = readInt("Enter Schedule ID: ");
            ScheduleNode* result = schedules.search(id);

            if (result == nullptr)
            {
                cout << "Schedule not found.\n";
                break;
            }

            string departure = readText("Enter new Departure Date (DD-MM-YYYY): ");
            string returning = readText("Enter new Return Date (DD-MM-YYYY): ");

            if (validScheduleDates(departure, returning) == false)
                break;

            result->data.departureDate = departure;
            result->data.returnDate = returning;

            cout << "Schedule updated successfully!\n";
            break;
        }
        case 5:
        {
            int id = readInt("Enter Schedule ID: ");

            if (schedules.remove(id))
                cout << "Schedule deleted successfully!\n";
            else
                cout << "Schedule not found.\n";

            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void routeManagement(RouteGraph& routes, DestinationAVL& destinations)
{
    int choice;

    do
    {
        cout << "\n========== ROUTE MANAGEMENT ==========\n";
        cout << "1. Add Route\n";
        cout << "2. Display All Routes\n";
        cout << "3. Search Direct Route\n";
        cout << "4. Find Shortest Path (Dijkstra)\n";
        cout << "5. Perform BFS\n";
        cout << "6. Perform DFS\n";
        cout << "7. Update Route\n";
        cout << "8. Delete Route\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        if (choice == 0)
            break;

        if (choice == 2)
        {
            routes.displayRoutes(destinations);
        }
        else if (choice >= 1 && choice <= 8)
        {
            if (destinations.empty())
            {
                cout << "Add destinations first.\n";
                continue;
            }

            cout << "\nAvailable destinations:\n";
            destinations.displayDestinations(true);
            int sourceID = readInt("Enter Source Destination ID: ");

            if (choice == 5)
                routes.BFS(sourceID, destinations);
            else if (choice == 6)
                routes.DFS(sourceID, destinations);
            else
            {
                int destinationID = readInt("Enter Target Destination ID: ");

                switch (choice)
                {
                case 1:
                {
                    int distance = readInt("Enter Distance (km): ");
                    routes.addRoute(sourceID, destinationID, distance);
                    break;
                }
                case 3:
                    routes.searchRoute(sourceID, destinationID);
                    break;
                case 4:
                    routes.dijkstra(sourceID, destinationID, destinations);
                    break;
                case 7:
                {
                    int distance = readInt("Enter New Distance (km): ");
                    routes.updateRoute(sourceID, destinationID, distance);
                    break;
                }
                case 8:
                    routes.deleteRoute(sourceID, destinationID);
                    break;
                }
            }
        }
        else
        {
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// =====================================================
// ADMIN LOGIN AND PANEL
// =====================================================

// Fixed credentials for our university project.
// A real application should not store passwords this way.
bool adminLogin()
{
    cout << "\n========== ADMIN LOGIN ==========\n";
    string username = readText("Enter username: ");
    string password = readText("Enter password: ");

    if (username == "admin" && password == "admin123")
    {
        cout << "Admin login successful!\n";
        return true;
    }

    cout << "Incorrect username or password.\n";
    return false;
}

void viewReports(CustomerList& customers, TourManagement& tours,
                 BookingList& bookings, ScheduleList& schedules,
                 RouteGraph& routes)
{
    cout << "\n========== SYSTEM REPORT ==========\n";
    cout << "Total Customers: " << customers.countCustomers() << endl;
    cout << "Total Tour Packages: " << tours.countTours() << endl;
    cout << "Total Destinations: " << routes.countDestinations() << endl;
    cout << "Total Bookings: " << bookings.countBookings() << endl;
    cout << "Pending Bookings: " << bookings.countStatus("Pending") << endl;
    cout << "Confirmed Bookings: " << bookings.countStatus("Confirmed") << endl;
    cout << "Rejected Bookings: " << bookings.countStatus("Rejected") << endl;
    cout << "Cancelled Bookings: " << bookings.countStatus("Cancelled") << endl;
    cout << "Total Schedules: " << schedules.countSchedules() << endl;
    cout << "Total Routes: " << routes.countRoutes() << endl;
}

void adminPanel(CustomerList& customers, CustomerHashTable& customerHash,
                TourManagement& tours, DestinationAVL& destinations,
                BookingList& bookings, BookingQueue& bookingQueue,
                BookingStack& bookingStack, BookingHashTable& bookingHash,
                ScheduleList& schedules, RouteGraph& routes)
{
    int choice;

    do
    {
        cout << "\n========== ADMIN PANEL ==========\n";
        cout << "1. Manage Customers\n";
        cout << "2. Manage Tour Packages\n";
        cout << "3. Manage Destinations\n";
        cout << "4. Manage Bookings\n";
        cout << "5. Manage Tour Schedules\n";
        cout << "6. Manage Tour Routes\n";
        cout << "7. View Reports\n";
        cout << "0. Logout\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
            customerManagement(customers, customerHash, bookings);
            break;
        case 2:
            tourManagementMenu(tours, destinations, bookings, schedules);
            break;
        case 3:
            destinationManagement(destinations, tours, routes);
            break;
        case 4:
            bookingManagement(bookings, bookingQueue, bookingStack,
                              bookingHash, customerHash, tours, destinations);
            break;
        case 5:
            scheduleManagement(schedules, tours, destinations);
            break;
        case 6:
            routeManagement(routes, destinations);
            break;
        case 7:
            viewReports(customers, tours, bookings, schedules, routes);
            break;
        case 0:
            cout << "Admin logged out successfully.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// =====================================================
// CUSTOMER LOGIN AND PANEL
// =====================================================

CustomerNode* customerLogin(CustomerHashTable& customerHash)
{
    cout << "\n========== CUSTOMER LOGIN ==========\n";

    int id = readInt("Enter Customer ID: ");
    string password = readText("Enter password: ");

    CustomerNode* customer = customerHash.search(id);

    if (customer == nullptr || customer->data.password != password)
    {
        cout << "Incorrect Customer ID or password.\n";
        return nullptr;
    }

    cout << "Customer login successful!\n";
    cout << "Welcome, " << customer->data.name << endl;

    return customer;
}

// Customers can search tours, but cannot change them.
void customerTourSearch(TourManagement& tours, DestinationAVL& destinations)
{
    int choice;

    do
    {
        cout << "\n========== SEARCH TOUR PACKAGES ==========\n";
        cout << "1. Search by Tour ID\n";
        cout << "2. Display Tours Sorted by Price\n";
        cout << "3. Search by Price Range\n";
        cout << "4. Find Cheapest Tour\n";
        cout << "5. Find Most Expensive Tour\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
        {
            int id = readInt("Enter Tour ID: ");
            tours.searchTour(id, destinations);
            break;
        }
        case 2:
            tours.displayByPrice();
            break;
        case 3:
            tours.priceRange();
            break;
        case 4:
            tours.cheapest();
            break;
        case 5:
            tours.expensive();
            break;
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// Customers can view routes and calculate distances, but not edit them.
void customerRoutes(RouteGraph& routes, DestinationAVL& destinations)
{
    int choice;

    do
    {
        cout << "\n========== VIEW TOUR ROUTES ==========\n";
        cout << "1. Display All Routes\n";
        cout << "2. Search Direct Route\n";
        cout << "3. Find Shortest Path\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
            routes.displayRoutes(destinations);
            break;
        case 2:
        case 3:
        {
            if (destinations.empty())
            {
                cout << "No destinations available.\n";
                break;
            }

            destinations.displayDestinations(true);

            int source = readInt("Enter Source Destination ID: ");
            int target = readInt("Enter Target Destination ID: ");

            if (choice == 2)
                routes.searchRoute(source, target);
            else
                routes.dijkstra(source, target, destinations);

            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void customerProfile(CustomerNode* customer)
{
    int choice;

    do
    {
        cout << "\n========== MY PROFILE ==========\n";
        cout << "Customer ID: " << customer->data.customerID << endl;
        cout << "Name: " << customer->data.name << endl;
        cout << "Email: " << customer->data.email << endl;
        cout << "Phone: " << customer->data.phone << endl;

        cout << "\n1. Update Profile\n";
        cout << "2. Change Password\n";
        cout << "0. Back\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
        {
            string name = readText("Enter new name: ");
            string email = readText("Enter new email: ");
            string phone = readText("Enter new phone: ");

            if (name.empty() || email.empty() || phone.empty())
            {
                cout << "All fields are required.\n";
                break;
            }

            customer->data.name = name;
            customer->data.email = email;
            customer->data.phone = phone;

            cout << "Profile updated successfully!\n";
            break;
        }
        case 2:
        {
            string oldPassword = readText("Enter current password: ");

            if (oldPassword != customer->data.password)
            {
                cout << "Incorrect password.\n";
                break;
            }

            string newPassword = readText("Enter new password: ");
            string confirm = readText("Confirm new password: ");

            if (newPassword.empty() || newPassword != confirm)
            {
                cout << "Passwords do not match or are empty.\n";
                break;
            }

            customer->data.password = newPassword;
            cout << "Password changed successfully!\n";
            break;
        }
        case 0:
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

void customerPanel(CustomerNode* customer, CustomerHashTable& customerHash,
                   TourManagement& tours, DestinationAVL& destinations,
                   BookingList& bookings, BookingQueue& bookingQueue,
                   BookingStack& bookingStack, BookingHashTable& bookingHash,
                   ScheduleList& schedules, RouteGraph& routes)
{
    int customerID = customer->data.customerID;
    int choice;

    do
    {
        cout << "\n========== CUSTOMER PANEL ==========\n";
        cout << "1. View Available Tours\n";
        cout << "2. Search Tour Packages\n";
        cout << "3. View Destinations\n";
        cout << "4. Book a Tour\n";
        cout << "5. Cancel Booking\n";
        cout << "6. My Bookings\n";
        cout << "7. View Tour Routes\n";
        cout << "8. My Profile\n";
        cout << "9. View Tour Schedules\n";
        cout << "0. Logout\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
            tours.displayAvailableTours(destinations);
            break;
        case 2:
            customerTourSearch(tours, destinations);
            break;
        case 3:
            destinations.displayDestinations();
            break;
        case 4:
            // Use the ID of the logged-in customer, not an entered ID.
            createBooking(bookings, bookingQueue, bookingHash,
                          customerHash, tours, destinations, customerID);
            break;
        case 5:
            cancelBooking(bookingQueue, bookingStack, bookingHash,
                          tours, customerID);
            break;
        case 6:
            bookings.displayCustomerBookings(customerID);
            break;
        case 7:
            customerRoutes(routes, destinations);
            break;
        case 8:
            customerProfile(customer);
            break;
        case 9:
            schedules.display();
            break;
        case 0:
            cout << "Customer logged out successfully.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);
}

// =====================================================
// MAIN MENU
// =====================================================

int main()
{
    CustomerList customerList;
    CustomerHashTable customerHash;
    TourManagement tours;
    DestinationAVL destinations;
    BookingList bookings;
    BookingQueue bookingQueue;
    BookingStack bookingStack;
    BookingHashTable bookingHash;
    ScheduleList schedules;
    RouteGraph routes;

    int choice;

    do
    {
        cout << "\n========== TOUR MANAGEMENT SYSTEM ==========\n";
        cout << "1. Admin Login\n";
        cout << "2. Customer Login\n";
        cout << "3. Customer Registration\n";
        cout << "0. Exit\n";

        choice = readInt("Enter choice: ");

        switch (choice)
        {
        case 1:
            if (adminLogin())
            {
                adminPanel(customerList, customerHash, tours, destinations,
                           bookings, bookingQueue, bookingStack, bookingHash,
                           schedules, routes);
            }
            break;
        case 2:
        {
            CustomerNode* customer = customerLogin(customerHash);

            if (customer != nullptr)
            {
                customerPanel(customer, customerHash, tours, destinations,
                              bookings, bookingQueue, bookingStack, bookingHash,
                              schedules, routes);
            }
            break;
        }
        case 3:
            registerCustomer(customerList, customerHash);
            break;
        case 0:
            cout << "\nThank you for using Tour Management System!\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}
