

#include <iostream>
#include <string>
using namespace std;
//healthprofile class currentlyy only for one type that is diabetic, if we want to add
//more health condiitoins this is the class we can edit

class HealthProfile {
public:
    bool isDiabetic; //just a flag if user has diabates or not

    //constructor so main sets it up
    HealthProfile(bool diabetic) : isDiabetic(diabetic) {}
};

//now this user class represents the person placing the order 
//you might be thinking why not have the healthprofile as a data member in user class 
//that is because not everyone has health issues, it should be different class entirely
//tho this class has a relationship with health profile class but not of inheritance

class User {
public:
    string name;
    HealthProfile profile;   // <-- the association: User HAS-A HealthProfile

    User(string n, HealthProfile p) : name(n), profile(p) {}
};


// CLASS: FoodItem its an ABSTRACT BASE CLASS
//every menu item (diabetic-friendly, regular, etc.) needs
// to answer two questions: "am I suitable for this health profile?" and
// "how do I print myself?". Instead of writing if/else chains on food
// TYPE everywhere else in the program, we havee declared these two questions
// ONCE here as pure virtual functions, and force every derived class to
// answer them in its own way. This is what lets main() treat ALL food
// items identically through a single FoodItem* pointer.


//since this is an abstract class this class cannot ever be instantiated
class FoodItem {
protected:
    // protected (not private) so derived classes can read these directly
    // without needing getters internally, while outside code still can't
    string name;
    double price;
    int calories;
    int sugarGrams;

public:
    // Base constructor: runs first whenever ANY derived object is built,
    // filling in the shared fields common to every food item.
    FoodItem(string n, double p, int cal, int sugar)
        : name(n), price(p), calories(cal), sugarGrams(sugar) {}

    virtual bool isSuitableFor(const HealthProfile& profile) const = 0;

    // Same idea for printing - each food type may want to show itself
    // differently (e.g. tagging itself as "Diabetic-Friendly").
    virtual void display() const = 0;

    // Getters: used by Order to total up price/calories without needing
    // direct access to protected members from outside the class hierarchy.
    double getPrice() const { return price; }
    int getCalories() const { return calories; }
    string getName() const { return name; }
//this destructor is marked virtual because since this is an abstract class deleting
//that implementation of it doesnt guarantee any derived class cleanup so marking it 
//virtual makes sure entire derived class cleanup is also done
  
    virtual ~FoodItem() {
        // nothing to clean up manually here (no raw pointers inside FoodItem
        // itself), but the destructor must still exist and be virtual
    }
};


//we have used concept of inheritance here by inheriting fooditem, it represents 
//item safe for diabetic patitent
class DiabeticFriendlyItem : public FoodItem {
public:
    // Calls the BASE class constructor (FoodItem(...)) to set up the
    // shared fields, then adds nothing extra - this subclass only differs
    // in BEHAVIOR (the overridden functions below), not in data.
    DiabeticFriendlyItem(string n, double p, int cal, int sugar)
        : FoodItem(n, p, cal, sugar) {}

    // "override" tells the compiler "this MUST match a virtual function in
    // the base class" - if the signature doesn't match, you get a compile
    // error instead of silently creating an unrelated new function.
    bool isSuitableFor(const HealthProfile& profile) const override {
        // by category, this dish is always diabetic-safe regardless of
        // the specific sugar number - that's the whole point of this type
        return true;
    }

    void display() const override {
        cout << "  [Diabetic-Friendly] " << name
             << " - Rs." << price
             << " | " << calories << " kcal, " << sugarGrams << "g sugar\n";
    }
};


//for this class we can see that te issuitable function gets overloaded
//to produce different results for diff claasses
class RegularItem : public FoodItem {
public:
    RegularItem(string n, double p, int cal, int sugar)
        : FoodItem(n, p, cal, sugar) {}

    bool isSuitableFor(const HealthProfile& profile) const override {
        // a regular item is unsafe for a diabetic user ONLY if its sugar
        // content crosses a threshold - this is the "customization" logic
        // the whole project is built around
        if (profile.isDiabetic && sugarGrams > 10) {
            return false;
        }
        return true;
    }

    void display() const override {
        cout << "  [Regular] " << name
             << " - Rs." << price
             << " | " << calories << " kcal, " << sugarGrams << "g sugar\n";
    }
};


//the restaurant class hold the menu, the menu is created here,
class Restaurant {
private:
    FoodItem** menu;   // dynamic array of FoodItem POINTERS
    int menuSize;

public:
    // CONSTRUCTOR + DYNAMIC MEMORY (Module 2): menuSize is a runtime value
    // (decided by how many dishes we want to offer), not a compile-time
    // constant, so we can't use a plain fixed-size array - we must "new" it.
    Restaurant(int size) : menuSize(size) {
        menu = new FoodItem*[menuSize];
        for (int i = 0; i < menuSize; i++) menu[i] = nullptr;
    }

    // Places a food item pointer into a specific menu slot.
    void setItem(int index, FoodItem* item) {
        if (index >= 0 && index < menuSize) {
            menu[index] = item;
        }
    }

    FoodItem* getItem(int index) const { return menu[index]; }
    int getMenuSize() const { return menuSize; }

    //since a restaurant is the owner of food items it can delete it too, hence a destructor
    ~Restaurant() {
        for (int i = 0; i < menuSize; i++) {
            delete menu[i];
        }
        delete[] menu;
    }
};


class Order {
private:
    FoodItem** items;     // dynamic array of pointers - Order owns THIS array
    int capacity;          // max items this order can hold
    int count;              // how many items currently added
    double totalPrice;
    int totalCalories;

public:
    // CONSTRUCTOR + DYNAMIC MEMORY: capacity is decided at runtime (we
    // don't know in advance how many items a customer will order), so the
    // backing array must be heap-allocated with "new", not a fixed array.
    Order(int cap) : capacity(cap), count(0), totalPrice(0.0), totalCalories(0) {
        items = new FoodItem*[capacity];
    }

    // DESTRUCTOR: frees only the pointer ARRAY this Order allocated.
    // Deliberately does NOT call delete on items[i] - those FoodItem
    // objects belong to the Restaurant (see Restaurant's destructor above),
    // so deleting them here too would be a double-free bug.
    ~Order() {
        delete[] items;
    }

    // Adds one food item reference into this order and updates running
    // totals. Returns false if the order is already full (capacity guard).
    bool addItem(FoodItem* item) {
        if (count >= capacity) return false;
        items[count] = item;
        count++;
        totalPrice += item->getPrice();
        totalCalories += item->getCalories();
        return true;
    }

    // OPERATOR OVERLOADING lets calling code write the more
    // natural "order += menuItem" instead of "order.addItem(menuItem)".
    // Member function because it modifies THIS Order (left-hand operand).
    Order& operator+=(FoodItem* item) {
        addItem(item);
        return *this;   // return by reference so the expression itself
                         // still evaluates to the (now-updated) Order
    }

    int getCount() const { return count; }
    FoodItem* getItem(int i) const { return items[i]; }
    double getTotalPrice() const { return totalPrice; }
    int getTotalCalories() const { return totalCalories; }

    //since ostream is not a memeber function we cannot define it here
    //so we use friend function here
    friend ostream& operator<<(ostream& out, const Order& order);
};

// Definition of the overloaded << operator, OUTSIDE the class body.
// Takes the stream and the Order by const reference (we only need to
// READ the order to print it, and const& avoids an unnecessary copy).
ostream& operator<<(ostream& out, const Order& order) {
    out << "\n------ RECEIPT ------\n";
    for (int i = 0; i < order.count; i++) {
        // POLYMORPHISM IN ACTION: even though items[i] is typed as
        // FoodItem*, calling display() here runs whichever derived
        // class's version actually matches the real object - decided
        // at runtime, not at compile time.
        order.items[i]->display();
    }
    out << "----------------------\n";
    out << "Total Price:    Rs." << order.totalPrice << "\n";
    out << "Total Calories: " << order.totalCalories << " kcal\n";
    out << "----------------------\n";
    return out;   //return the stream
}

//main drives one single order end to end
int main() {
   //we set up the user and their health profile
    HealthProfile profile(true);  //we have set that this user has diabetes
    User user("Zash", profile);

    cout << "Customer: " << user.name
         << " | Diabetic: " << (user.profile.isDiabetic ? "Yes" : "No") << "\n\n";

    //here we are setting up  a restaurant and its menu
    Restaurant restaurant(2);
    restaurant.setItem(0, new DiabeticFriendlyItem("Grilled Chicken Salad", 180.0, 250, 3));
    restaurant.setItem(1, new RegularItem("Chocolate Lava Cake", 120.0, 450, 35));

    // show the menu, flagging suitability per item
    // CONCEPT: Polymorphism - looping through FoodItem* and calling
    // isSuitableFor()/display() without knowing or caring which exact
    // derived type each slot actually holds.
    cout << "Menu (filtered for this customer's health profile):\n";
    for (int i = 0; i < restaurant.getMenuSize(); i++) {
        FoodItem* item = restaurant.getItem(i);
        item->display();
        bool ok = item->isSuitableFor(user.profile);
        cout << "    -> Suitable for you? " << (ok ? "YES" : "NO (too much sugar for diabetic profile)") << "\n";
    }

    // build the order using only suitable items
    // CONCEPT: Composition + Dynamic Memory (Order's own constructor runs,
    // allocating its internal pointer array) + Operator Overloading (+=)
    Order order(restaurant.getMenuSize());   // capacity = worst case, all items fit
    for (int i = 0; i < restaurant.getMenuSize(); i++) {
        FoodItem* item = restaurant.getItem(i);
        if (item->isSuitableFor(user.profile)) {
            order += item;   // overloaded += instead of order.addItem(item)
        }
    }

   //op overloadinf
    cout << order;   // triggers operator<<(cout, order)

    //the destructor will run after this line of return 0 and every user and restaurant
    //WILL BE DESTROYED
    return 0;
}