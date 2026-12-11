
# Presentation Script: Health-Aware Restaurant Dining System

---

# Part 1: Zash's Part (Introduction and Code, Lines 1 to ~101)

## Introduction (about 1 minute)

> "Good morning everyone. Our project is a **health-aware dining system** for restaurants.
>
> Think about how restaurants work today. Many have moved to iPad menus, and most take table reservations online. But when you book a table, the restaurant knows your name and your party size, and nothing about your health. A diabetic guest still gets the same menu as everyone else and has to read every dish carefully, or ask the waiter.
>
> Our idea: **when a guest books a table, they add their health condition.** The restaurant's iPad menu then adapts to that profile. It flags which dishes are suitable, and only suitable dishes can be added to the order. The restaurant serves better, and the guest eats safely without the stress.
>
> We've built the core of this in C++ using Object-Oriented Programming: classes, inheritance, polymorphism, dynamic memory and operator overloading. Right now it supports one condition, diabetes, but the design lets us add more without rewriting existing code.
>
> I'll walk you through the first half of the code, and my teammate Ujwal will cover the rest."

## Headers and HealthProfile (lines 1 to 13)

> "We include `iostream` for input and output and `string` for text. Our first class is **HealthProfile**. It has one flag, `isDiabetic`, and a constructor so `main` can set it up. This is the only class we would edit to add more conditions, like hypertension or allergies."

## User (lines 16 to 27)

> "The **User** class is the guest who has booked the table. It has a name and a HealthProfile. This is an **association**, a HAS-A relationship, not inheritance. We kept it as a separate class on purpose, because a user is not a kind of health profile, and not every guest has a health condition."

## FoodItem, the Abstract Base Class (lines 30 to 75)

> "This is the heart of the design. **FoodItem** is an **abstract class**, so you can never create a plain FoodItem. Every dish has to answer two questions: 'Am I suitable for this health profile?' and 'How do I display myself?'
>
> We declare these as **pure virtual functions**, the ones ending in `= 0`, and force every child class to answer them in its own way.
>
> The data members (name, price, calories, sugar) are **protected**, so derived classes can use them directly but outside code cannot touch them. The constructor fills these shared fields. The getters let the Order class read price and calories safely.
>
> Finally, the **virtual destructor**. When we delete a derived object through a base pointer, a virtual destructor ensures the derived class's cleanup runs too. Without it we would get partial destruction and possible memory leaks."

## DiabeticFriendlyItem (lines 78 to ~101)

> "This class **inherits publicly** from FoodItem. Its constructor calls the base constructor to set up the shared fields. It adds no new data, only new **behaviour**.
>
> We use the `override` keyword, which makes the compiler check that we are really overriding a base function. In `isSuitableFor`, this class always returns true, because a dish in this category is diabetic-safe by definition. In `display`, it prints itself tagged as Diabetic-Friendly, with price, calories and sugar.
>
> Now I'll hand over to Ujwal, who will explain RegularItem, Restaurant, Order and main."

---

# Part 2: Ujwal's Part (Code, Line 102 to the End)

## Handover

> "Thanks, Zash. I'll continue from where the diabetic-friendly class ends, and cover RegularItem, Restaurant, Order, and then run the program in main."

## RegularItem (lines 102 to ~128)

> "RegularItem is our second child of FoodItem. It also inherits publicly and calls the base constructor, so name, price, calories and sugar are set up the same way.
>
> The difference is in `isSuitableFor`. Same function name and same signature as the base class, but a different answer. A regular dish is unsafe for a diabetic guest only if its sugar content crosses a threshold, here 10 grams. If the guest is diabetic and sugar is above 10, it returns false. Otherwise it returns true.
>
> This is **polymorphism through overriding**. Two classes answer the same question differently, and the program doesn't need if/else chains on food type anywhere. In `display`, it tags itself as Regular."

## Restaurant (lines ~131 to ~160)

> "The **Restaurant** class owns the menu. The menu is a **dynamic array of FoodItem pointers**, declared as `FoodItem**`. We use `new` in the constructor because the menu size is decided at runtime, not compile time. Every slot starts as nullptr so nothing points to garbage.
>
> `setItem` places a dish into a slot with a bounds check, so we can't write outside the array. The getters let other code read the menu.
>
> The key part is the **destructor**. Since the restaurant owns the dishes, it deletes each one and then deletes the array itself. Because FoodItem has a virtual destructor, each dish is cleaned up correctly through the base pointer."

## Order (lines ~163 to ~215)

> "The **Order** class represents what the table orders. It stores a dynamic array of FoodItem pointers, a capacity, a count, and running totals for price and calories.
>
> The constructor allocates the array with `new`. The destructor frees **only the array**, not the dishes. The dishes belong to the Restaurant, so deleting them here too would cause a **double free**. Order just holds references to them.
>
> `addItem` has a capacity guard. It returns false if the order is full, otherwise it stores the item and updates the totals.
>
> Then **operator overloading**. We overload `+=` so we can write `order += item` instead of `order.addItem(item)`. It is a member function because it modifies the order on the left side, and it returns `*this` by reference.
>
> We also declare `operator<<` as a **friend function**. `ostream` is on the left side, so it can't be a member of Order, but it still needs access to Order's private data, which is why it is a friend."

## The << Operator (lines ~218 to ~235)

> "Here is the definition of the `<<` operator, outside the class. It takes the stream and the order by **const reference**, so there is no copy and the order can't be modified.
>
> It prints the receipt header, then loops through the items and calls `display()`. This is **polymorphism in action**. Each item is stored as a FoodItem pointer, but the call runs the version of the real object, decided at runtime. Then it prints the total price and calories and returns the stream, so calls can be chained."

## main (lines ~238 to the end)

> "Now main, where everything comes together for one table's order.
>
> First, we create a HealthProfile with diabetes set to true, and a User named Zash. This simulates a guest who added their condition while booking.
>
> Then we create a Restaurant with two dishes: a Grilled Chicken Salad, which is a DiabeticFriendlyItem, and a Chocolate Lava Cake, which is a RegularItem. Both are stored in the same menu array through FoodItem pointers.
>
> We loop through the menu, calling `display` and `isSuitableFor` on each without knowing the actual type. The salad is suitable. The lava cake has 35 grams of sugar, so it is flagged as not suitable.
>
> Next, we create an Order and add only the suitable items using `+=`. Finally, `cout << order` prints the receipt.
>
> At `return 0`, the destructors run automatically. The Order frees its array, and the Restaurant frees the dishes and its own array, so there are no memory leaks."

## Output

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

## Closing

> "And this is the output. The customer is shown as diabetic, both dishes are listed with their suitability, the cake is rejected, and the receipt contains only the salad: Rs.180 and 250 calories.
>
> To tie this back to our idea: in a real restaurant, this profile would come from the reservation form, and this menu would be the iPad menu at the table. Today it supports diabetes only, but because of the abstract FoodItem design, adding new conditions or new dish types means adding classes, not rewriting existing code. Thank you."

---

# Notes for Both Presenters

- Line numbers are approximate and depend on your editor's formatting. Adjust them to match your file.
- `isSuitableFor` is **overridden**, not overloaded. Overloading means the same name with different parameters. Overriding means the same signature in a derived class, resolved at runtime. Consider fixing the code comment that says "overloaded".
- Likely viva questions:
  - Why is `FoodItem` abstract?
  - Why is the destructor virtual?
  - Why doesn't `Order` delete the items?
  - Why is `operator<<` a friend?
  - Why does `+=` return a reference?