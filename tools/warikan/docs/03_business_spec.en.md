# Bill-Splitting App Business Layer Specification

## 1. Purpose

This document defines the calculation logic, state management, and data model for the bill-splitting app.
See the UI Specification for details on what the UI displays and how its controls work.

## 2. Terminology

| Term | Description |
| --- | --- |
| Bill total | The total amount to be split. |
| Rounding unit | The increment to which the amount per person is rounded. |
| Payment group | A group of participants with a shared ratio and a specified headcount. |
| Ratio | The relative weight of a participant's share, with Standard set to 1.0. |
| Weighted headcount | The sum of ratio × headcount across all groups. |
| Base amount | The bill total divided by the weighted headcount. |
| Amount per person | The base amount × the ratio, rounded to the nearest rounding unit. |
| Subtotal | The amount per person × the headcount. |

## 3. Data Model

### 3.1 WarikanSession

Represents the overall state of the bill-splitting calculation.

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| totalAmount | number | Yes | The bill total. An integer of at least 1. |
| roundingUnit | number | Yes | The rounding unit. An integer of at least 1. |
| groups | PaymentGroup[] | Yes | An array of payment groups. |
| calculationResult | CalculationResult \| null | No | The calculation result. null until the calculation runs. |
| collectionMembers | CollectionMember[] | Yes | An array of participants from whom payment is to be collected. An empty array until the entries are generated. |

### 3.2 PaymentGroup

Represents a payment group.

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| id | string | Yes | The ID used to identify the group in the UI. |
| name | string | Yes | The group name. |
| ratio | number | Yes | The payment ratio. A number greater than 0. |
| count | number | Yes | The headcount. An integer of at least 1. |

### 3.3 CalculationResult

Represents the overall calculation result.

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| rows | CalculationRow[] | Yes | The calculation results for each group. |
| totalCalculated | number | Yes | The sum of the group subtotals. |
| difference | number | Yes | totalAmount - totalCalculated. |
| isBalanced | boolean | Yes | true if difference is 0. |

### 3.4 CalculationRow

Represents the calculation result for one group.

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| groupId | string | Yes | The ID of the corresponding PaymentGroup. |
| groupName | string | Yes | The group name. |
| ratio | number | Yes | The payment ratio. |
| count | number | Yes | The headcount. |
| amountPerPerson | number | Yes | The amount per person. |
| subtotal | number | Yes | The group subtotal. |

### 3.5 CollectionMember

Represents a participant from whom payment is to be collected.

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| id | string | Yes | The participant ID. |
| label | string | Yes | The display name, for example `Higher 1`. |
| groupId | string | Yes | The ID of the corresponding PaymentGroup. |
| groupName | string | Yes | The group name. |
| amount | number | Yes | The amount to collect. |
| collected | boolean | Yes | true if payment has been collected. |

### 3.6 CollectionSummary

Represents the totals and counts used to track payment collection.

| Field | Type | Required | Description |
| --- | --- | --- | --- |
| plannedTotal | number | Yes | The total amount to collect. |
| collectedTotal | number | Yes | The total amount collected. |
| uncollectedTotal | number | Yes | The total amount outstanding. |
| collectedCount | number | Yes | The number of participants who have paid. |
| uncollectedCount | number | Yes | The number of participants whose payments are outstanding. |

## 4. Initial Values

The initial state is as follows.

```json
{
  "totalAmount": 50000,
  "roundingUnit": 500,
  "groups": [
    { "name": "Higher", "ratio": 1.5, "count": 2 },
    { "name": "Standard", "ratio": 1.0, "count": 6 },
    { "name": "Lower", "ratio": 0.5, "count": 2 }
  ],
  "calculationResult": null,
  "collectionMembers": []
}
```

## 5. Bill-Splitting Calculation Logic

### 5.1 Inputs

The calculation takes the following inputs.

- totalAmount
- roundingUnit
- groups

### 5.2 Input Validation

Validate the following before running the calculation.

| Input | Condition |
| --- | --- |
| totalAmount | An integer of at least 1 |
| roundingUnit | An integer of at least 1 |
| groups | At least one entry |
| group.name | A nonempty string |
| group.ratio | A number greater than 0 |
| group.count | An integer of at least 1 |

If validation fails, leave the calculation result unchanged.

### 5.3 Calculating the Base Amount

Calculate the weighted headcount using the following formula.

```text
weightedCount = sum(group.ratio * group.count)
```

Calculate the base amount using the following formula.

```text
baseAmount = totalAmount / weightedCount
```

### 5.4 Calculating the Amount per Person

Calculate the unrounded amount per person for each group using the following formula.

```text
rawAmountPerPerson = baseAmount * group.ratio
```

Use the rounding unit to calculate the amount per person as follows.

```text
amountPerPerson = round(rawAmountPerPerson / roundingUnit) * roundingUnit
```

`round` rounds to the nearest integer, with halves rounded up.

### 5.5 Calculating Subtotals

Calculate each group subtotal using the following formula.

```text
subtotal = amountPerPerson * group.count
```

### 5.6 Checking the Total

Calculate the total of the results using the following formula.

```text
totalCalculated = sum(row.subtotal)
```

Calculate the difference from the bill total using the following formula.

```text
difference = totalAmount - totalCalculated
```

Check whether the totals balance using the following condition.

```text
isBalanced = difference === 0
```

### 5.7 Adjusting for the Difference

If rounding leaves a nonzero `difference`, adjust for it.

Apply the adjustment to the payment group with the highest ratio.
If multiple groups share the highest ratio, use the group that appears first in display order.

Calculate the adjustment as follows.

```text
adjustedSubtotal = originalSubtotal + difference
adjustedAmountPerPerson = adjustedSubtotal / group.count
```

If `adjustedAmountPerPerson` is fractional, skip the adjustment and display `difference`, because the adjusted subtotal cannot be shown as equal whole-number amounts per person.

After applying the adjustment, recalculate `totalCalculated`, `difference`, and `isBalanced`.

## 6. Calculation Example

Input

| Item | Value |
| --- | ---: |
| Bill total | 50,000 |
| Rounding unit | 500 |

Payment groups

| Group name | Ratio | Headcount |
| --- | ---: | ---: |
| Higher | 1.5 | 2 |
| Standard | 1.0 | 6 |
| Lower | 0.5 | 2 |

Calculation

```text
weightedCount = 1.5 * 2 + 1.0 * 6 + 0.5 * 2
              = 10

baseAmount = 50000 / 10
           = 5000

Higher   = round((5000 * 1.5) / 500) * 500 = 7500
Standard = round((5000 * 1.0) / 500) * 500 = 5000
Lower    = round((5000 * 0.5) / 500) * 500 = 2500
```

Results

| Group name | Amount per person | Headcount | Subtotal |
| --- | ---: | ---: | ---: |
| Higher | 7,500 | 2 | 15,000 |
| Standard | 5,000 | 6 | 30,000 |
| Lower | 2,500 | 2 | 5,000 |

```text
totalCalculated = 50000
difference = 0
isBalanced = true
```

## 7. Generating Collection Members

### 7.1 Input

Use a CalculationResult as the input for generating collection members.

### 7.2 Generation Rules

Generate `count` CollectionMember entries for each CalculationRow.
Use the following format for the display name.

```text
{groupName} {sequence number}
```

Example

```text
Higher 1
Higher 2
Standard 1
Standard 2
```

Set `amount` on each CollectionMember to `amountPerPerson` from the corresponding CalculationRow.
Initialize `collected` to false for each CollectionMember.

## 8. Calculating the Collection Summary

Calculate the following from the CollectionMember array.

```text
plannedTotal = sum(member.amount)
collectedTotal = sum(member.amount where member.collected === true)
uncollectedTotal = plannedTotal - collectedTotal
collectedCount = count(member where member.collected === true)
uncollectedCount = count(member where member.collected === false)
```

## 9. Resetting State

Once a calculation has run or payment collection is underway, reset the calculation result and collection members if any of the following changes occur.

- The bill total changes
- The rounding unit changes
- A payment group is added
- A payment group is removed
- A group name changes
- A ratio changes
- A headcount changes

State after reset

```json
{
  "calculationResult": null,
  "collectionMembers": []
}
```

## 10. Display Formatting

### 10.1 Amounts

Display amounts as integers with a separator every three digits and append `円`.

Example

```text
50000 -> 50,000円
7500 -> 7,500円
```

### 10.2 Headcounts

Display headcounts as integers followed by `人`.

Example

```text
2 -> 2人
```
