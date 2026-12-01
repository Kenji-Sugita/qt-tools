# Warikan App Use Case Definition / Use Case Specification

## 1. Purpose

This document defines the use cases for the Warikan bill-splitting app.
The app takes the total bill amount, rounding increment, and the ratio and headcount for each payment group, then calculates the amount per person and the subtotal for each group.
The app also uses the calculation results to generate a list of participants to collect from and lets the organizer track collection status.

## 2. Scope

The following features are in scope.

- Entering bill-splitting parameters
- Adding payment groups
- Deleting payment groups
- Calculating split amounts
- Reviewing calculation results
- Starting collection tracking
- Updating collection status

The following features are out of scope.

- User authentication
- Database storage
- Integration with external services
- Sharing across devices
- Reading receipt images
- Payment processing

## 3. Actors

| Actor | Description |
| --- | --- |
| Organizer | The user who enters the total bill amount, payment groups, and headcounts, and manages the calculation results and collection status. |

## 4. Use Case List

| ID | Name | Overview |
| --- | --- | --- |
| UC-01 | Enter bill-splitting parameters | The organizer enters the total bill amount, rounding increment, and payment groups. |
| UC-02 | Add a payment group | The organizer adds a new payment group. |
| UC-03 | Delete a payment group | The organizer deletes a payment group that is no longer needed. |
| UC-04 | Calculate split amounts | The app calculates the amounts for each group based on the inputs. |
| UC-05 | Review calculation results | The organizer reviews the amount per person and subtotal for each group and checks whether the total matches the bill. |
| UC-06 | Start collection tracking | The app uses the calculation results to create one collection entry per participant. |
| UC-07 | Update collection status | The organizer toggles each participant’s status between Collected and Outstanding. |

## 5. UC-01 Enter Bill-Splitting Parameters

### 5.1 Purpose

Enter the parameters needed to split the bill.

### 5.2 Preconditions

- The app is visible.
- The Bill Split screen is displayed.

### 5.3 Basic Flow

1. The organizer enters the total bill amount.
2. The organizer enters the rounding increment.
3. The organizer enters the group name, ratio, and headcount for each payment group.
4. The app retains the entered values on the screen.

### 5.4 Alternative Flow

- If the organizer changes any input, the app treats the existing calculation results and collection records as unconfirmed.

### 5.5 Exception Flow

- If the total bill amount, rounding increment, ratio, or headcount is invalid, the app displays an error when the calculation is run.

### 5.6 Postconditions

- The inputs needed to run the calculation are present on the screen.

## 6. UC-02 Add a Payment Group

### 6.1 Purpose

Add a group of participants with a different payment ratio.

### 6.2 Preconditions

- The Bill Split screen is displayed.

### 6.3 Basic Flow

1. The organizer selects “Add Group.”
2. The app adds one new payment group.
3. The app displays input fields for the new payment group.

### 6.4 Postconditions

- There is one more payment group.

## 7. UC-03 Delete a Payment Group

### 7.1 Purpose

Delete a payment group that is no longer needed.

### 7.2 Preconditions

- At least one payment group is displayed.

### 7.3 Basic Flow

1. The organizer selects “Delete” on the payment group to be removed.
2. The app deletes the selected payment group.

### 7.4 Exception Flow

- If only one payment group remains, the app keeps it because the calculation requires at least one group.

### 7.5 Postconditions

- The selected payment group has been removed from the screen.

## 8. UC-04 Calculate Split Amounts

### 8.1 Purpose

Calculate the amount per person and the subtotal for each group based on the inputs.

### 8.2 Preconditions

- The total bill amount has been entered.
- The rounding increment has been entered.
- At least one payment group has been entered.

### 8.3 Basic Flow

1. The organizer selects “Calculate.”
2. The app validates the inputs.
3. The app calculates the amount per person for each payment group.
4. The app calculates the subtotal for each payment group.
5. The app displays the calculation results.

### 8.4 Exception Flow

- If any input is invalid, the app displays an error and skips the calculation.

### 8.5 Postconditions

- The calculation results are displayed.

## 9. UC-05 Review Calculation Results

### 9.1 Purpose

Allow the organizer to check the calculation results and see any difference between the calculated total and the total bill amount.

### 9.2 Preconditions

- The bill-splitting calculation is complete.

### 9.3 Basic Flow

1. The app displays each group’s name, amount per person, headcount, and subtotal.
2. The app displays the calculated total.
3. The app indicates whether the calculated total matches the total bill amount.

### 9.4 Postconditions

- The organizer can verify the calculation results.

## 10. UC-06 Start Collection Tracking

### 10.1 Purpose

Use the calculation results to start tracking collections for individual participants.

### 10.2 Preconditions

- The bill-splitting calculation is complete.

### 10.3 Basic Flow

1. The organizer selects “Go to Collection Tracking.”
2. The app uses the calculation results to create one collection entry per participant.
3. The app displays the Collection Tracking screen.

### 10.4 Postconditions

- The list of participants to collect from is displayed.
- Each participant’s initial status is Outstanding.

## 11. UC-07 Update Collection Status

### 11.1 Purpose

Track whether each participant’s payment has been collected or is still outstanding.

### 11.2 Preconditions

- The Collection Tracking screen is displayed.
- At least one collection entry exists.

### 11.3 Basic Flow

1. The organizer toggles the participant’s collection status.
2. The app updates the participant’s status to Collected or Outstanding.
3. The app recalculates and displays the total collected and the total outstanding.

### 11.4 Postconditions

- The participant’s collection status has been updated.
- The collection summary has been updated.
