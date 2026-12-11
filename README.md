# Health-Aware Restaurant Dining System

A C++ OOP mini project that personalizes a restaurant's digital menu based on
a guest's health condition, captured at the time of table reservation.

## The Idea
Restaurants now use iPad menus and online reservations, but the restaurant
knows nothing about a guest's health. With this system:

1. A guest books a table and **adds their health condition** (e.g., diabetes).
2. The restaurant's iPad menu **flags dishes** as suitable or unsuitable.
3. Only **suitable dishes** can be added to the order.
4. A receipt shows the order with total price and calories.

The restaurant serves better, and the guest dines safely without having to
read every dish carefully.

## Class Design

| Class | Role |
|---|---|
| `HealthProfile` | Stores the guest's health condition(s). Currently: diabetic flag |
| `User` | The guest with the reservation; **has-a** `HealthProfile` (association) |
| `FoodItem` | **Abstract base class** for every dish |
| `DiabeticFriendlyItem` | Derived class: always safe for diabetic guests |
| `RegularItem` | Derived class: unsafe for diabetics if sugar > 10g |
| `Restaurant` | Owns the menu (dynamic array of `FoodItem*`) |
| `Order` | The table's order; totals price and calories |

## OOP Concepts Demonstrated

- **Abstraction**: `FoodItem` with pure virtual functions
- **Inheritance**: `DiabeticFriendlyItem` and `RegularItem` derive from `FoodItem`
- **Polymorphism**: one `FoodItem*` works for every dish type, with runtime dispatch
- **Encapsulation**: protected data members with public getters
- **Association / Composition**: `User` has a `HealthProfile`; `Restaurant` owns its menu
- **Dynamic Memory**: menu and order arrays allocated with `new`, freed in destructors
- **Virtual Destructor**: safe cleanup through base pointers
- **Operator Overloading**: `+=` to add items, `<<` to print the receipt
- **Friend Function**: `operator<<` accesses `Order`'s private data

## How to Run

```bash
g++ main.cpp -o health_dining
./health_dining
```

## Sample Output

```
Customer: Zash | Diabetic: Yes

Menu (filtered for this customer's health profile):
  [Diabetic-Friendly] Grilled Chicken Salad - Rs.180 | 250 kcal, 3g sugar
    -> Suitable for you? YES
  [Regular] Chocolate Lava Cake - Rs.120 | 450 kcal, 35g sugar
    -> Suitable for you? NO (too much sugar for diabetic profile)

------ RECEIPT ------
  [Diabetic-Friendly] Grilled Chicken Salad - Rs.180 | 250 kcal, 3g sugar
----------------------
Total Price:    Rs.180
Total Calories: 250 kcal
----------------------
```

## Future Scope
- More conditions: hypertension, gluten intolerance, nut allergies
- Integration with reservation platforms and restaurant iPad menus
- Alerts to the kitchen/chef about guests' dietary needs
- Menu items that suggest healthier substitutes automatically
- Input from real user data instead of hardcoded values
