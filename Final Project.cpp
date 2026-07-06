#include <iostream>
#include <string>
using namespace std;

// ---------------------------- Booking Stack System ----------------------------
class Booking {
public:
    string customer;
    int room_No;
    string type;
    int nights;
    string date;
    string status;
    Booking* next;

    Booking(string c_name, int r_num, string r_type, int night, string dat, string stat = "Confirmed") {
        customer = c_name;
        room_No = r_num;
        type = r_type;
        nights = night;
        date = dat;
        status = stat;
        next = nullptr;
    }

    void display() {
        cout<<"Customer Name: "<<customer<<"\n";
        cout<<"Room Number: "<<room_No<<"\n";
        cout<<"Room Type: "<<type<<"\n";
        cout<<"Number of Nights: "<<nights<<"\n";
        cout<<"Booking Date: "<<date<<"\n";
        cout<<"Status: "<<status<<"\n";
        cout<<"-----------------------------\n";
    }
};

class BookingStack {
private:
    Booking* top;
public:
    BookingStack() { top = nullptr; }
    bool isEmpty() { return top == nullptr; }

    void pushBooking(string c_name, int r_num, string r_type, int night, string dat) {
        Booking* newBooking = new Booking(c_name, r_num, r_type, night, dat);
        newBooking->next = top;
        top = newBooking;
        cout<<"\nBooking added successfully:\n";
        newBooking->display();
    }

    void popBooking() {
        if (isEmpty()) {
            cout<<"\nNo Bookings to remove\n";
            return;
        }
        Booking* temp = top;
        top = top->next;
        temp->status = "Rolled Back";
        cout<<"\nBooking rolled back:\n";
        temp->display();
        delete temp;
    }

    void peekBooking() {
        if(isEmpty()) {
            cout<<"\nNo Bookings available\n";
            return;
        }
        cout<<"\nMost Recent Booking:\n";
        top->display();
    }

    void display() {
        if(isEmpty()) {
            cout<<"\nNo Bookings to show\n";
            return;
        }
        Booking* current = top;
        cout<<"\nAll Bookings:\n";
        while(current != nullptr) {
            current->display();
            current = current->next;
        }
    }

    void count_Room(string r_type) {
        int count = 0;
        Booking* current = top;
        while(current != nullptr) {
            if(current->type == r_type)
                count++;
            current = current->next;
        }
        cout<<"\nTotal Bookings for Room Type '"<<r_type<<"': "<<count<<"\n";
    }

    void filter_by_customer(string name) {
        int found = 0;
        Booking* current = top;
        cout<<"\nBookings for Customer: "<<name<<"\n";
        while(current != nullptr) {
            if(current->customer == name) {
                current->display();
                found++;
            }
            current = current->next;
        }
        if(found == 0)
            cout<<"No Bookings found for this Customer\n";
    }
};

void runBookingStackSystem() {
    BookingStack stack;
    int choice;
    do {
        cout<<"\n----- Hotel Booking History System -----\n";
        cout<<"1. Add New Booking\n";
        cout<<"2. Cancel Most Recent Booking\n";
        cout<<"3. View Most Recent Booking\n";
        cout<<"4. Display All Booking History\n";
        cout<<"5. Check If Room is Empty\n";
        cout<<"6. Count Bookings by Room Type\n";
        cout<<"7. Filter Bookings by Customer Name\n";
        cout<<"8. Exit to Main Menu\n";
        cout<<"Enter your choice: ";
        cin>>choice;
        switch (choice) {
            case 1: {
                string c_name, r_type, dat;
                int r_num, night;
                cout<<"Enter Customer Name: ";
                cin.ignore(); getline(cin, c_name);
                cout<<"Enter Room Number: "; cin>>r_num;
                cout<<"Enter Room Type (Single/Double/Suite): "; cin>>r_type;
                cout<<"Enter No. of Nights for Stay: "; cin>>night;
                cout<<"Enter Booking Date: "; cin>>dat;
                stack.pushBooking(c_name, r_num, r_type, night, dat);
                break;
            }
            case 2: stack.popBooking(); break;
            case 3: stack.peekBooking(); break;
            case 4: stack.display(); break;
            case 5: cout<<(stack.isEmpty() ? "\nStack is empty.\n" : "\nStack has Bookings.\n"); break;
            case 6: {
                string r_type;
                cout<<"Enter Room Type to Count (Single/Double/Suite): "; cin>>r_type;
                stack.count_Room(r_type);
                break;
            }
            case 7: {
                string name;
                cout<<"Enter Customer Name to Filter: ";
                cin.ignore(); getline(cin, name);
                stack.filter_by_customer(name);
                break;
            }
            case 8: cout<<"Returning to Main Menu...\n"; break;
            default: cout<<"Invalid choice. Please try again!!!\n";
        }
    } while(choice != 8);
}

// ---------------------------- Hotel Room Manager ----------------------------
struct Room {
    int roomID;
    string type;
    string status;
    Room *nextRoom;
};

struct Floor {
    int floorNumber;
    Room *roomHead;
    Floor *nextFloor;
};

class Hotel {
private:
    Floor *floorHead;
public:
    Hotel() { floorHead = nullptr; }

    void createHotel(int totalFloors, int roomsPerFloor) {
        for (int i = 1; i <= totalFloors; i++) {
            Floor *newFloor = new Floor;
            newFloor->floorNumber = i;
            newFloor->roomHead = nullptr;
            newFloor->nextFloor = nullptr;

            for (int j = 1; j <= roomsPerFloor; j++) {
                Room *newRoom = new Room;
                newRoom->roomID = i * 100 + j;
                newRoom->type = "";
                newRoom->status = "Ready";
                newRoom->nextRoom = newFloor->roomHead;
                newFloor->roomHead = newRoom;
            }

            newFloor->nextFloor = floorHead;
            floorHead = newFloor;
        }
    }

    void assignRoomTypes() {
        Floor *currentFloor = floorHead;
        while (currentFloor != nullptr) {
            Room *currentRoom = currentFloor->roomHead;
            while (currentRoom != nullptr) {
                cout << "Enter type for Room " << currentRoom->roomID << " (Single/Double/Suite): ";
                cin >> currentRoom->type;
                currentRoom = currentRoom->nextRoom;
            }
            currentFloor = currentFloor->nextFloor;
        }
    }

    void updateRoomStatus(int roomID) {
        Floor *currentFloor = floorHead;
        while (currentFloor != nullptr) {
            Room *currentRoom = currentFloor->roomHead;
            while (currentRoom != nullptr) {
                if (currentRoom->roomID == roomID) {
                    cout << "Enter new status (Ready, Booked, Occupied, Unavailable): ";
                    cin >> currentRoom->status;
                    return;
                }
                currentRoom = currentRoom->nextRoom;
            }
            currentFloor = currentFloor->nextFloor;
        }
        cout << "Room not found.\n";
    }

    void displayRoomInfo(int roomID) {
        Floor *currentFloor = floorHead;
        while (currentFloor != nullptr) {
            Room *currentRoom = currentFloor->roomHead;
            while (currentRoom != nullptr) {
                if (currentRoom->roomID == roomID) {
                    cout << "Room ID: " << currentRoom->roomID << ", Type: " << currentRoom->type << ", Status: " << currentRoom->status << "\n";
                    return;
                }
                currentRoom = currentRoom->nextRoom;
            }
            currentFloor = currentFloor->nextFloor;
        }
        cout << "Room not found.\n";
    }

    void displayRoomsOnFloor(int floorNumber) {
        Floor *currentFloor = floorHead;
        while (currentFloor != nullptr) {
            if (currentFloor->floorNumber == floorNumber) {
                Room *currentRoom = currentFloor->roomHead;
                cout << "Rooms on Floor " << floorNumber << ":\n";
                while (currentRoom != nullptr) {
                    cout << "Room ID: " << currentRoom->roomID << ", Type: " << currentRoom->type << ", Status: " << currentRoom->status << "\n";
                    currentRoom = currentRoom->nextRoom;
                }
                return;
            }
            currentFloor = currentFloor->nextFloor;
        }
        cout << "Floor not found.\n";
    }
};

void runHotelRoomSystem() {
    Hotel hotel;
    int floors, rooms;
    cout << "Enter number of floors: ";
    cin >> floors;
    cout << "Enter number of rooms per floor: ";
    cin >> rooms;
    hotel.createHotel(floors, rooms);
    hotel.assignRoomTypes();

    int choice;
    do {
        cout << "\n1. Update Room Status\n2. Display Room Info\n3. View Rooms on Floor\n4. Exit to Main Menu\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: {
                int roomID;
                cout << "Enter Room ID: ";
                cin >> roomID;
                hotel.updateRoomStatus(roomID);
                break;
            }
            case 2: {
                int roomID;
                cout << "Enter Room ID: ";
                cin >> roomID;
                hotel.displayRoomInfo(roomID);
                break;
            }
            case 3: {
                int floorNumber;
                cout << "Enter Floor Number: ";
                cin >> floorNumber;
                hotel.displayRoomsOnFloor(floorNumber);
                break;
            }
        }
    } while (choice != 4);
}

// ---------------------------- Booking Request Queue System ----------------------------
struct Date {
    int day, month, year;
};

struct BookingRequest {
    string customerName;
    string roomType;
    int nights;
    bool isPriority;
    Date requestDate;
    BookingRequest *next;

    BookingRequest() { next = nullptr; }
};

class RequestQueue {
private:
    BookingRequest *front, *rear;
    int size;
public:
    RequestQueue() { front = rear = nullptr; size = 0; }
    bool isEmpty() { return front == nullptr; }

    void enqueue(string name, string type, int nights, bool priority, Date date) {
        BookingRequest *newRequest = new BookingRequest();
        newRequest->customerName = name;
        newRequest->roomType = type;
        newRequest->nights = nights;
        newRequest->isPriority = priority;
        newRequest->requestDate = date;

        if (isEmpty()) front = rear = newRequest;
        else { rear->next = newRequest; rear = newRequest; }
        size++;
    }

    BookingRequest *dequeue() {
        if (isEmpty()) return nullptr;
        BookingRequest *temp = front;
        front = front->next;
        if (front == nullptr) rear = nullptr;
        size--;
        return temp;
    }

    int getSize() { return size; }

    void displayQueue() {
        if (isEmpty()) { cout << "Queue is empty.\n"; return; }
        BookingRequest *temp = front;
        while (temp != nullptr) {
            cout << "\nCustomer: " << temp->customerName
                 << "\nRoom Type: " << temp->roomType
                 << "\nNights: " << temp->nights
                 << "\nPriority: " << (temp->isPriority ? "High" : "Regular")
                 << "\nDate: " << temp->requestDate.day << "/"
                 << temp->requestDate.month << "/" << temp->requestDate.year
                 << "\n-----------------------";
            temp = temp->next;
        }
    }

    bool cancelRequest(string customerName) {
        if (isEmpty()) return false;
        BookingRequest *temp = front, *prev = nullptr;
        while (temp != nullptr) {
            if (temp->customerName == customerName) {
                if (prev == nullptr) front = temp->next;
                else prev->next = temp->next;
                if (temp == rear) rear = prev;
                delete temp;
                size--;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }
};

class BookingSystem {
private:
    RequestQueue priorityQueue;
    RequestQueue regularQueue;
    const int PROCESS_TIME = 10;
    const int BATCH_SIZE = 10;
public:
    void addBookingRequest() {
        string name, type;
        int nights;
        bool priority;
        Date date;

        cout << "\nEnter customer name: ";
        cin >> name;
        cout << "Enter room type (Single/Double/Suite): ";
        cin >> type;
        cout << "Enter number of nights: ";
        cin >> nights;
        cout << "Is this a priority booking? (1 for Yes, 0 for No): ";
        cin >> priority;
        cout << "Enter request date (DD MM YYYY): ";
        cin >> date.day >> date.month >> date.year;

        if (priority) {
            priorityQueue.enqueue(name, type, nights, priority, date);
            cout << "Priority booking request added!\n";
        } else {
            regularQueue.enqueue(name, type, nights, priority, date);
            cout << "Regular booking request added!\n";
        }
    }

    void processRequests() {
        cout << "\nProcessing Booking Requests...\n";
        while (!priorityQueue.isEmpty()) {
            BookingRequest *request = priorityQueue.dequeue();
            cout << "Processing PRIORITY request for " << request->customerName << "... Booking Confirmed!\n";
        }

        int processed = 0;
        while (!regularQueue.isEmpty() && processed < BATCH_SIZE) {
            BookingRequest *request = regularQueue.dequeue();
            cout << "Processing REGULAR request for " << request->customerName << "... Booking Confirmed!\n";
            delete request;
            processed++;
        }

        if (processed == 0)
            cout << "No regular bookings to process.\n";
    }

    void displayStatus() {
        cout << "\n--- Queue Status ---";
        cout << "\nPriority Requests: " << priorityQueue.getSize();
        cout << "\nRegular Requests: " << regularQueue.getSize();
        cout << "\n\n--- Priority Queue Details ---";
        priorityQueue.displayQueue();
        cout << "\n\n--- Regular Queue Details ---";
        regularQueue.displayQueue();
    }

    void displayWaitTime() {
        int priorityWait = priorityQueue.getSize() * PROCESS_TIME;
        int regularWait = (regularQueue.getSize() * PROCESS_TIME) + priorityWait;
        cout << "\nEstimated Wait Times:";
        cout << "\nPriority Queue: " << priorityWait << " minutes";
        cout << "\nRegular Queue: " << regularWait << " minutes\n";
    }

    void cancelBookingRequest() {
        string name;
        cout << "Enter the customer name to cancel booking: ";
        cin >> name;
        bool cancelled = priorityQueue.cancelRequest(name);
        if (!cancelled)
            cancelled = regularQueue.cancelRequest(name);
        cout << (cancelled ? "Booking cancelled.\n" : "No booking found for that name.\n");
    }
};

void runBookingRequestSystem() {
    BookingSystem system;
    int choice;
    do {
        cout << "\n\n=== Galaxy Hotel Booking System ===";
        cout << "\n1. Add Booking Request";
        cout << "\n2. Process Requests";
        cout << "\n3. Display Queue Status";
        cout << "\n4. Check Wait Time";
        cout << "\n5. Cancel Booking Request";
        cout << "\n6. Exit to Main Menu";
        cout << "\nEnter choice: ";
        cin >> choice;
        switch (choice) {
            case 1: system.addBookingRequest(); break;
            case 2: system.processRequests(); break;
            case 3: system.displayStatus(); break;
            case 4: system.displayWaitTime(); break;
            case 5: system.cancelBookingRequest(); break;
            case 6: cout << "Returning to Main Menu...\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 6);
}

// ---------------------------- Main Menu ----------------------------
int main() {
    int mainChoice;
    do {
        cout << "\n\n===== Main Hotel Management System Menu =====";
        cout << "\n1. Booking Stack System (History)";
        cout << "\n2. Hotel Room Management System";
        cout << "\n3. Booking Request Queue System";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> mainChoice;

        switch(mainChoice) {
            case 1: runBookingStackSystem(); break;
            case 2: runHotelRoomSystem(); break;
            case 3: runBookingRequestSystem(); break;
            case 4: cout << "Thank you for using the Hotel System!\n"; break;
            default: cout << "Invalid option. Please try again.\n";
        }
    } while (mainChoice != 4);

    return 0;
}
