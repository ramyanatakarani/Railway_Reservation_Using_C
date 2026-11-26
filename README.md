# 🚆 Railway Reservation System in C

A menu-driven **Railway Reservation System** developed using C programming. The project manages confirmed bookings, waiting-list passengers, berth allocation, ticket cancellation, and passenger details using **singly linked lists** and **file handling**.

---

## ✨ Project Highlights

### ♻️ Smart Berth Reusability

The same berth can be allocated to multiple passengers when their journey intervals do not overlap.

For example, a passenger travelling from **Sangam to Tirupathi** and another travelling from **Tirupathi to Bangalore** can use the same berth because their journeys do not overlap.

| Passenger | From | To | Berth |
|---|---|---|---:|
| Passenger 1 | Sangam | Tirupathi | 1 |
| Passenger 2 | Tirupathi | Bangalore | 1 |

**Overlap condition:**

```c
new_from < old_to && old_from < new_to
```

If this condition is true, the journeys overlap and that berth cannot be assigned to the new passenger.

---

## 🚉 Train Route

The project uses one fixed train route:

| Position | Station |
|---:|---|
| 0 | Sangam |
| 1 | Nellore |
| 2 | Tirupathi |
| 3 | Chittor |
| 4 | Bangalore |

A passenger's journey is represented using the interval:

```text
[from_pos, to_pos)
```

The starting station is included, and the destination station is excluded from the occupied journey interval.

---

## 🛏️ Berth Allocation

The system contains **10 berths**:

- Berths 1–5: Lower berth
- Berths 6–10: Upper berth

### Age-based allocation priority

| Passenger age | Allocation order |
|---|---|
| Above 60 | All lower berths first, then upper berths |
| 60 or below | Lower and upper berths alternately |

The system checks whether a berth is available for the passenger's complete journey. If a berth is already occupied during any overlapping part of that journey, it checks the next berth.

If no suitable berth is available, the passenger is added to the waiting list.

---

## 🎟️ Main Features

- Book a ticket by entering passenger details.
- Generate a unique booking ID.
- Allocate lower and upper berths based on age priority.
- Reuse a berth for non-overlapping journeys.
- Add passengers to the waiting list when no berth is available.
- Cancel a confirmed ticket using its booking ID.
- Promote an eligible waiting-list passenger when a berth becomes available after cancellation.
- Search for passengers in confirmed and waiting lists.
- Display confirmed and waiting-list passengers separately.
- Save and load passenger records using text files.

---

## 🔄 Cancellation and Waiting List

When a confirmed ticket is cancelled:

1. The passenger is searched using the booking ID.
2. The cancelled passenger's berth number and journey details are saved.
3. The passenger is removed from the confirmed list.
4. The waiting list is checked for a passenger whose complete journey fits within the cancelled journey interval.
5. The first eligible passenger is moved to the confirmed list and assigned the released berth.

This allows the system to use available berths efficiently.

---

## 👤 Passenger Details

Each passenger record stores:

| Field | Description |
|---|---|
| Booking ID | Unique passenger booking number |
| Name | Passenger name |
| Age | Passenger age |
| From | Starting station |
| To | Destination station |
| Berth number | Allocated berth number |
| Berth type | Lower or Upper |
| Next | Pointer to the next passenger node |

---

## 🧠 Data Structures and Concepts Used

- Structures
- Pointers
- Singly linked lists
- Dynamic memory allocation
- Functions
- Conditional statements and loops
- String handling
- File handling

---

## 📂 File Handling

The project stores passenger information in two separate text files:

| File | Purpose |
|---|---|
| `Confirmed.txt` | Stores confirmed ticket details |
| `Waiting.txt` | Stores waiting-list passenger details |

When the program starts, saved records are loaded back into the linked lists. This helps retain booking information between program executions.

---

## 🧩 Main Functions

| Function | Purpose |
|---|---|
| `valid_journey()` | Validates the selected source and destination |
| `generate_booking_id()` | Generates a unique booking ID |
| `allocate_berth()` | Checks berth availability and allocates a suitable berth |
| `add_end()` | Adds a passenger node at the end of a linked list |
| `book_ticket()` | Books a ticket or adds the passenger to the waiting list |
| `cancel_ticket()` | Cancels a confirmed ticket and checks waiting-list promotion |
| `search_booking()` | Searches for a booking in confirmed and waiting lists |
| `display_confirmed()` | Displays confirmed passengers |
| `display_waiting()` | Displays waiting-list passengers |
| `save_file()` | Saves passenger records to text files |
| `read_file()` | Loads passenger records from text files |

---

## 🛠️ Technologies Used

- **Language:** C
- **Compiler:** GCC
- **Editor:** Visual Studio Code
- **Build automation:** GNU Make
- **Data storage:** Text files

---

## ⚙️ How to Compile and Run

### Option 1: Using Makefile

Keep the `Makefile`, `project.h`, and all `.c` files in the same project directory.

Build the project:

```bash
make
```

Run the program:

```bash
./railway.exe
```

Remove generated object files and the executable:

```bash
make clean
```

**Note:** GNU Make must be installed and available in your terminal to use these commands.

### Option 2: Compile using GCC directly

If you do not want to use Makefile, compile the source files with:

```bash
gcc allocate_berth.c book_ticket.c cancel_ticket.c main.c other_func_definitions.c -o railway.exe
```

Then run:

```bash
./railway.exe
```

---

## 🎯 Conclusion

The Railway Reservation System demonstrates how linked lists, pointers, dynamic memory allocation, and file handling can be used to manage ticket bookings. Its berth-reuse logic supports multiple non-overlapping journeys on the same berth, while cancellation and waiting-list promotion help make effective use of available berths.

---

**Project Developed By:** Ramya Natakarani
