# Manual Test Plan (Maryam - Testing)

Fill the last column while running the GUI. "Expected" is what the program should do.

| # | Module | Test | Input | Expected | Pass/Fail |
|---|---|---|---|---|---|
| 1 | Patient | Empty name | Name empty, other fields valid | Message "Name cannot be empty", nothing added | |
| 2 | Patient | Invalid age | Age = 0, then 130 | Message "Age must be between 1 and 120" | |
| 3 | Patient | Bad phone | `0300123` | Message "Phone must be 10-13 digits" | |
| 4 | Patient | Valid patient | Ali Khan, 30, M, 03001234567, Fever | "Patient registered successfully", appears in list, form clears | |
| 5 | Patient | Search by name | `khan` (lower case) | Ali Khan shown | |
| 6 | Patient | Search by phone | `0300` | Matching patients shown | |
| 7 | Patient | Search no match | `zzz` | "Results: 0" | |
| 8 | Patient | Delete | Click Del on a row | Row removed, their appointments removed | |
| 9 | Doctor | Fee = 0 | Fee empty | Message "Fee must be greater than 0" | |
| 10 | Doctor | Add doctor | Dr. Sara, Cardiology, 9am-1pm, 1500 | Appears in list | |
| 11 | Doctor | Search | `cardio` | Only cardiology doctors | |
| 12 | Appointment | Unknown patient | Patient ID 999 | "No patient with that ID" (red text shows live) | |
| 13 | Appointment | Bad date | `32-12-2026`, `2026-12-20` | "Date must be DD-MM-YYYY" | |
| 14 | Appointment | Valid booking | Patient 1, Doctor 1, `20-12-2026` | "Appointment booked", listed with names | |
| 15 | Appointment | Duplicate | Same patient, doctor, date again | "This appointment is already booked" | |
| 16 | Appointment | Cancel | Click Cancel | Row removed | |
| 17 | Billing | Auto fee | Doctor ID of a Rs 1500 doctor | "Consultation fee: Rs 1500" preview | |
| 18 | Billing | Calculation | Fee 1500 + medicine 500 + room 2000, discount 10% | Total Rs 3600 | |
| 19 | Billing | Discount > 100 | Discount 150 | "Discount must be between 0 and 100 %" | |
| 20 | Billing | Pay | Click Pay | Status PAID, Collected / Pending totals update | |
| 21 | Billing | Receipt | Click Receipt | `receipt_<id>.txt` created in program folder with correct amounts | |
| 22 | Files | Persistence | Add data, close with Save & Exit, reopen | All data still there | |
| 23 | UI | Scrolling | Add 20+ patients, use mouse wheel | List scrolls, no overflow | |
| 24 | UI | Navigation | Press Esc on any screen | Returns to main menu | |

Automated checks (`./hospital --test`) cover tests 1-3, 5, 9, 12-15, 18-19 and 22 at the logic level.
