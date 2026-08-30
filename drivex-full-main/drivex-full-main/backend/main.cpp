#include <iostream>
#include <vector>
using namespace std;

// ===============================
// 🧠 BASE CLASS (ENCAPSULATION)
// ===============================
class Vehicle
{
protected:
    string name;
    int pricePerDay;

public:
    Vehicle(string n, int p)
    {
        name = n;
        pricePerDay = p;
    }

    virtual void display()
    {
        cout << "Vehicle: " << name << ", Price/Day: ₹" << pricePerDay << endl;
    }

    int getPrice()
    {
        return pricePerDay;
    }

    string getName()
    {
        return name;
    }
};

// ===============================
// 🧠 INHERITANCE
// ===============================
class Car : public Vehicle
{
    int seats;

public:
    Car(string n, int p, int s) : Vehicle(n, p)
    {
        seats = s;
    }

    void display() override
    {
        cout << "Car: " << name << ", Price: ₹" << pricePerDay
             << ", Seats: " << seats << endl;
    }
};

class Bike : public Vehicle
{
    int cc;

public:
    Bike(string n, int p, int c) : Vehicle(n, p)
    {
        cc = c;
    }

    void display() override
    {
        cout << "Bike: " << name << ", Price: ₹" << pricePerDay
             << ", Engine: " << cc << "cc" << endl;
    }
};

// ===============================
// 🧠 ABSTRACTION (INTERFACE)
// ===============================
class Payment
{
public:
    virtual void pay(int amount) = 0;
};

class UPI : public Payment
{
public:
    void pay(int amount)
    {
        cout << "Paid ₹" << amount << " using UPI" << endl;
    }
};

class Card : public Payment
{
public:
    void pay(int amount)
    {
        cout << "Paid ₹" << amount << " using Card" << endl;
    }
};

// ===============================
// 🧠 BOOKING CLASS (POLYMORPHISM)
// ===============================
class Booking
{
protected:
    Vehicle *vehicle;
    int days;

public:
    Booking(Vehicle *v, int d)
    {
        if (d <= 0)
            throw "Invalid number of days!";
        vehicle = v;
        days = d;
    }

    virtual int calculateTotal()
    {
        return vehicle->getPrice() * days;
    }

    virtual void showDetails()
    {
        vehicle->display();
        cout << "Days: " << days << endl;
        cout << "Total: ₹" << calculateTotal() << endl;
    }
};

// ===============================
// 🧠 POLYMORPHISM (OVERRIDING)
// ===============================
class PremiumBooking : public Booking
{
public:
    PremiumBooking(Vehicle *v, int d) : Booking(v, d) {}

    int calculateTotal() override
    {
        int base = vehicle->getPrice() * days;
        return base + (base * 0.2); // 20% extra charge
    }

    void showDetails() override
    {
        cout << "🌟 Premium Booking" << endl;
        Booking::showDetails();
    }
};

// ===============================
// 🚀 MAIN FUNCTION
// ===============================
int main()
{

    cout << "===== DriveX OOP System =====" << endl;

    try
    {
        // Vehicles
        Car c1("Swift", 2000, 5);
        Bike b1("Pulsar", 800, 150);

        // Display vehicles
        c1.display();
        b1.display();

        cout << "------------------------" << endl;

        // Normal Booking
        Booking b(&c1, 3);
        b.showDetails();

        cout << "------------------------" << endl;

        // Premium Booking (Polymorphism)
        Booking *pb = new PremiumBooking(&b1, 4);
        pb->showDetails();

        cout << "------------------------" << endl;

        // Payment (Abstraction)
        Payment *p;

        p = new UPI();
        p->pay(pb->calculateTotal());

        p = new Card();
        p->pay(b.calculateTotal());
    }
    catch (const char *msg)
    {
        cout << "❌ Error: " << msg << endl;
    }

    return 0;
}