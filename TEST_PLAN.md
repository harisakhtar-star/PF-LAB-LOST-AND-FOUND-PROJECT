# Test Plan – IST Lost and Found Management System

Fill in the **Result** column with `Pass` or `Fail` while you test. If a test fails, write what actually happened in the **Notes** column. This table can be copied into the project report.

**Tester:** ____________________  **Date:** ____________________  **Windows / Qt version:** ____________________

## Before you start

1. Build and run the application once, so it creates `lost_items.txt` and `found_items.txt` in the same folder as the program.
2. To test Browse and Search quickly, close the app and copy the two files from the `sample_data` folder over those two files. (The path of the data folder is shown in the "Saved in:" popup after any successful report.)
3. Run the application again.

---

## A. Navigation

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| A1 | Start the application | Window opens on the Dashboard page, the Dashboard button is highlighted | | |
| A2 | Click Report Lost Item | Lost form is shown, the button is highlighted | | |
| A3 | Click Report Found Item | Found form is shown (labels say "Where found?" and "Date Found") | | |
| A4 | Click Browse Items | Browse page is shown | | |
| A5 | Click Dashboard | Dashboard page is shown again | | |
| A6 | Drag the window corner to make it as small as it allows | Everything stays visible; on the report forms a scrollbar appears when the content does not fit | | |

## B. Report Lost Item (validation)

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| B1 | Click Submit with an empty form | Red box lists 5 problems; nothing is saved | | |
| B2 | Name = single letter `A`, everything else valid | "Item name must be at least 2 characters." | | |
| B3 | Name = only spaces | "Item name is required." | | |
| B4 | Leave category as "Select category..." | "Please select a category." | | |
| B5 | Description = `short` (5 letters) | "Description must be at least 10 characters." | | |
| B6 | Description with 301 or more characters | "Description must be 300 characters or fewer." | | |
| B7 | Location = `Li` | "Location must be at least 3 characters." | | |
| B8 | Contact = `12345` | Contact error message | | |
| B9 | Contact = `0300-1234567` | Accepted | | |
| B10 | Contact = `03001234567`, `+923001234567`, `0300 123 4567` | All accepted | | |
| B11 | Contact = `name@example.com` | Accepted | | |
| B12 | Contact = `name@example`, `@example.com`, `a@@b.com` | All rejected | | |
| B13 | Open the date picker and try to select tomorrow | Future dates cannot be selected | | |
| B14 | Fill a valid form and click Submit | Popup "Lost report saved" with Reference ID and file path; form clears | | |
| B15 | Type `a|b` in the name field and submit with valid data | Saved; the `|` is shown as `/` in Browse | | |
| B16 | Type a description on 3 lines (press Enter) | Saved without breaking the file; shown on one line | | |
| B17 | Fill some fields and click Clear | All fields empty, error box hidden | | |

## C. Report Found Item

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| C1 | Submit an empty Found form | Same 5 errors as the Lost form | | |
| C2 | Submit a valid Found report | Popup "Found report saved"; record goes to `found_items.txt` | | |
| C3 | Submit a Found report, then check the Lost list | Lost list does **not** contain the found item | | |

## D. File saving and persistence

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| D1 | Start the app for the first time (delete both txt files first) | Both files are created automatically, no error | | |
| D2 | Submit three Lost reports | Reference IDs are 1, 2, 3 | | |
| D3 | Open `lost_items.txt` in Notepad | Three lines, one per record, fields separated by `\|` | | |
| D4 | Close the app completely and run it again, open Browse | All three records are still there | | |
| D5 | After restarting, submit another Lost report | Reference ID continues (4) | | |
| D6 | Found list IDs | Found IDs start from 1 independently of the Lost list | | |

## E. Browse and details

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| E1 | Open Browse with empty files | "No lost items have been reported yet." | | |
| E2 | Open Browse with sample data | 8 lost records, newest (highest ID) at the top | | |
| E3 | Switch the drop-down to Found Items | 6 found records are shown | | |
| E4 | Click a row | Details panel shows category, description, location, date and contact | | |
| E5 | Report a new item while the app is running, then open Browse | The new record is already in the table | | |

## F. Search

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| F1 | Search `wallet` (Lost list) | Only the wallet record | | |
| F2 | Search `WALLET` | Same result (capital letters do not matter) | | |
| F3 | Search `wal` | Same result (part of a word) | | |
| F4 | Search `phone` | Finds iPhone 13 (by name and category) | | |
| F5 | Search `black wallet` | Finds the Black Leather Wallet | | |
| F6 | Search `wallet black` | Same result (word order does not matter) | | |
| F7 | Search `zzz` | Empty table, "No records match your search." | | |
| F8 | Clear the search box (X button) | All records come back | | |
| F9 | Type only spaces | All records shown | | |
| F10 | Search with the Found list selected | Searches the Found records only | | |

## G. Update (Edit)

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| G1 | Open Browse without selecting a row | Edit Selected button is grey and cannot be clicked | | |
| G2 | Select a row | Edit Selected turns blue | | |
| G3 | Click Edit Selected | Edit window opens with the current values filled in | | |
| G4 | Double-click a row | Edit window opens | | |
| G5 | Clear the name and set contact to `123`, click Save Changes | Errors shown, window stays open, file unchanged | | |
| G6 | Click Cancel | Window closes, record unchanged | | |
| G7 | Change location and contact, Save Changes | "Record updated" popup; table and details show new values | | |
| G8 | Check the txt file in Notepad | The line has the new values; the number of lines is the same; ID unchanged | | |
| G9 | Restart the app and open Browse | The edited values are still there | | |
| G10 | Edit a Found record | Updates in the Found list; Lost list untouched | | |

## H. Exit

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| H1 | Click Exit with all forms empty | Application closes immediately | | |
| H2 | Type something in a report form, then click Exit | Asks "Exit anyway?" | | |
| H3 | Answer No | Application stays open, text still there | | |
| H4 | Answer Yes | Application closes | | |
| H5 | Type in a form and close with the window's X button | Same question as H2 | | |

## I. Robustness (damaged or missing files)

| ID | Steps | Expected result | Result | Notes |
|---|---|---|---|---|
| I1 | Close the app, delete `lost_items.txt`, start the app | File is created again; no crash | | |
| I2 | Make `lost_items.txt` completely empty | Browse shows "No lost items have been reported yet." | | |
| I3 | Add a line of random text to the file | Browse still works; the bad line is ignored | | |
| I4 | Copy a record line so that two lines have the same ID | Only the first one is shown | | |
| I5 | Open the txt file in another program that locks it, then submit a report | Either it saves, or an error message is shown and the form keeps your text | | |

---

**Summary:** ____ tests passed out of ____ . Failed test IDs: ____________________
