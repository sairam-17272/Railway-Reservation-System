# Railway Reservation System
An Advanced Data Structures (25CS21001) PBL project in C, B.Tech CSE (Cyber Security), second year, first semester.

## Features
- Six sample train schedules; route search (case-insensitive linear search).
- Bubble sort by fare and selection sort by train number, using an index array.
- Ticket booking, unique 10-digit PNR, enquiry, cancellation and reservation chart.
- Seat availability validation and restoration after cancellation.

## Run
Compile with GCC:
```sh
gcc -std=c11 -Wall -Wextra railway_reservation.c -o railway
./railway
```
On Windows, run `railway.exe` after compiling with GCC.

## Data structures and algorithms
| Operation | Technique | Time complexity |
|---|---|---|
| Route / train lookup | Linear search | O(n) |
| PNR lookup | Linear search | O(p) |
| Fare sort | Bubble sort | O(n²), best O(n) |
| Train number sort | Selection sort | O(n²) |
| Free seat search | Check confirmed records for each seat | O(s × p) |
Here n is the number of trains, p the number of passenger records, and s the train's seat capacity. Arrays of structures hold train and passenger data. 

## Implementation notes
The supplied report contains the opening part of the source code and descriptions of the remaining algorithms. This implementation completes those algorithms. It uses long long for portable 10-digit PNR values and finds genuinely vacant seats after cancellations, avoiding duplicate assignments. Train data is illustrative, not live railway information. Bookings are in memory only and reset on exit; this is an academic prototype, not a real ticket booking service.

## Files
- railway_reservation.c: complete C source.
- sample_output.txt: output from a local test run.
