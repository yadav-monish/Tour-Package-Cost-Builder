# Tour Package Cost Builder

This is my C++ OOP lab project (P130). It is a console program that works out the cost of a tour package for a travel agency.

You choose a destination and how many days you want to go. You can also add some activities if you like. The program then prints a bill that shows exactly how much is going on the destination, the hotel and each activity, so you can see where the total is coming from. If you want, you can add a second package and the program will join both into one combo package.

## What the program does

- Shows 5 destinations (Jaipur, Goa, Manali, Kerala, Udaipur), each with its own per-day rate
- Asks the user for the destination and the number of days
- Hotel rate is fixed at Rs. 3000 per night
- Lets the user pick up to 4 activities (City Tour, Camel Safari, Scuba Diving, Houseboat)
- Prints every cost separately: destination, hotel and each activity
- Adds 10% agency margin and 5% GST at the end
- Combines two packages into a combo using the + operator
- Asks again if the user enters a wrong number

## OOP concepts I used

- **Function overloading**: `buildPackage()` is written twice, once with (destination, days) and once with (destination, days, activities)
- **Operator overloading**: the `+` operator is overloaded in the `Package` class to make a combo package
- **Structures**: `Destination` and `Activity` hold the rate tables
- **Class and objects**: `Package` class stores and displays one package
- **Constructor**: `Package()` sets default values when an object is made
- **Array of objects**: `Package q[2]` stores the packages

## How the cost is calculated

```
destination cost = days x per-day rate
hotel cost       = (days - 1) nights x 3000
total            = destination + hotel + activities
margin           = 10% of total
GST              = 5% of (total + margin)
final amount     = total + margin + GST
```

Example: Manali for 5 days with Scuba Diving
- Manali: 5 x 3000 = 15000
- Hotel: 4 nights x 3000 = 12000
- Scuba Diving: 4000
- Total = 31000, margin = 3100, GST = 1705
- Final amount = **Rs. 35805**

## Sample output

```
===== Manali (5 din) =====
Ghoomne ka kharcha : Rs. 15000
Hotel (4 raat x Rs. 3000) : Rs. 12000
Scuba Diving : Rs. 4000
--------------------------------
Total          : Rs. 31000
Margin (10%)   : Rs. 3100
GST (5%)       : Rs. 1705
Aapko dena hoga: Rs. 35805
```

## How to run

I used Dev C++. Open `tour_package_short.cpp`, press F11 and it will compile and run.

You can also use g++:

```
g++ tour_package_short.cpp -o tour_package
./tour_package
```

## Things I want to add later

- Let the user choose the hotel type
- Save the bill in a text file

Made by [Your Name], Roll No. [Your Roll Number]
