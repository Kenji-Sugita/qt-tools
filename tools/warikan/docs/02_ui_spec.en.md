# Warikan App UI Specification

## 1. Purpose

This document defines the Warikan app’s screens, displayed information, input fields, actions, and error messages.
The UI supports the use cases defined in the Use Case Specification.

## 2. Screen List

| Screen ID | Screen Name | Overview |
| --- | --- | --- |
| SCR-1 | Bill Split | Accepts the total bill amount, rounding increment, and payment groups, and displays the calculation results. |
| SCR-2 | Collection Tracking | Tracks collection status for participants generated from the calculation results. |

## 3. Shared UI

### 3.1 App Header

Display the following information at the top of the screen.

- Label `WARIKAN SPA`
- Title `Warikan App`
- Description `Enter the total bill amount and payment groups to split the bill by ratio, round the amounts, and adjust for any difference. You can then track payments in the same app.`

### 3.2 Tabs

Display the following tabs for switching between screens.

| Tab Name | Destination |
| --- | --- |
| Bill Split | SCR-1 |
| Collection Tracking | SCR-2 |

Select the `Bill Split` tab by default.

### 3.3 Notification Area

Display messages about inputs, calculations, and collection tracking.

Example messages

- `Split amounts calculated`
- `Changing the inputs resets the calculation results and collection records.`
- `Check your inputs`

## 4. SCR-1 Bill Split Screen

### 4.1 Screen Purpose

Allow the organizer to enter the bill-splitting parameters and review the amounts for each group.

### 4.2 Layout

At desktop widths, display the input area and the results area in two columns.
At narrow widths, display them in a single column with the input area first and the results area below it.

```text
[Input Area] [Results Area]
```

### 4.3 Input Area

Use `SCR-1 Bill Split Screen` as the input area heading.

#### 4.3.1 Total Bill Amount

| Item | Details |
| --- | --- |
| Label | Total Bill Amount |
| Input Type | Number |
| Default Value | `50000` |
| Required | Yes |
| Notes | Enter an integer greater than 0. |

#### 4.3.2 Rounding Increment

| Item | Details |
| --- | --- |
| Label | Rounding Increment |
| Input Type | Number |
| Default Value | `500` |
| Required | Yes |
| Notes | Enter an integer of at least 1. |

#### 4.3.3 Payment Groups

Display payment groups as individual cards.
Display the following items on each card.

| Item | Details |
| --- | --- |
| Group Heading | Shows the display order, for example `Group 1` or `Group 2`. |
| Group Name | Text input. |
| Ratio | Numeric input. The value must be greater than 0. |
| Headcount | Numeric input. The value must be an integer of at least 1. |
| Delete | Button that deletes the group. |

Display these three payment groups by default.

| Group Name | Ratio | Headcount |
| --- | ---: | ---: |
| Higher Share | 1.5 | 2 |
| Standard Share | 1.0 | 6 |
| Lower Share | 0.5 | 2 |

#### 4.3.4 Add Group

| Item | Details |
| --- | --- |
| Label | Add Group |
| Behavior | Adds a new payment group at the end of the list. |
| Default Values | The group name is blank, the ratio is `1.0`, and the headcount is `1`. |

#### 4.3.5 Calculate

| Item | Details |
| --- | --- |
| Label | Calculate |
| Behavior | Validates the inputs and calculates the split amounts. |

### 4.4 Results Area

Use `Calculation Results` as the results area heading.

When the calculation is complete, display the following table.

| Column | Details |
| --- | --- |
| Group Name | Name of the payment group. |
| Per Person | Amount per person in the group. |
| Headcount | Number of people in the group. |
| Subtotal | Amount per person × headcount. |

Display the total check below the results table.

| Item | Details |
| --- | --- |
| Total Check | Show `OK` if the calculated total matches the total bill amount and `Difference` otherwise. |
| Result: Total | Display the calculated total in yen. |

When the calculation is complete, display the `Go to Collection Tracking` button.

### 4.5 Initial Display

On initial display, prefill the inputs with their default values.
The app may start in a state where the calculation is pending.

### 4.6 Behavior When Inputs Change

If any input changes after calculation, reset the existing calculation results and collection records.
Display `Changing the inputs resets the calculation results and collection records.` in the notification area.

### 4.7 Validation

Validate the following when the calculation is run.

| Field | Condition | Error |
| --- | --- | --- |
| Total Bill Amount | Integer of at least 1 | `Enter a total bill amount of at least 1 as a whole number.` |
| Rounding Increment | Integer of at least 1 | `Enter a rounding increment of at least 1 as a whole number.` |
| Group Name | Nonempty | `Enter a group name.` |
| Ratio | Number greater than 0 | `Enter a ratio greater than 0.` |
| Headcount | Integer of at least 1 | `Enter a headcount of at least 1 as a whole number.` |

If there are multiple errors, display them together in an easy-to-review format.

## 5. SCR-2 Collection Tracking Screen

### 5.1 Screen Purpose

Track whether payments are Collected or Outstanding for the participants generated from the calculation results.

### 5.2 Display Conditions

If there are no calculation results, indicate on the Collection Tracking screen that a calculation is required.
If calculation results exist, display the collection list.

### 5.3 Collection List

Display the following columns.

| Column | Details |
| --- | --- |
| Name / Group | Participant name, generated from the group name and a sequential number, for example `Higher Share 1`. |
| Amount | Amount the participant is to pay. |
| Status | `Outstanding` or `Collected`. |
| Action | Button that toggles the status. |

### 5.4 Toggling Status

If the participant’s status is Outstanding, label the action button `Mark as Collected`.
If the participant’s status is Collected, label the action button `Mark as Outstanding`.

### 5.5 Collection Summary

Display the following above or below the list.

| Item | Details |
| --- | --- |
| Total Expected | Sum of the amounts due from all participants on the collection list. |
| Collected | Sum of the amounts for participants marked as Collected. |
| Outstanding | Sum of the amounts for participants marked as Outstanding. |

Update the collection summary immediately whenever a status changes.

## 6. Design Guidelines

### 6.1 Overall Design

- Give the interface a restrained, businesslike appearance so users can focus on splitting the bill and tracking payments.
- Use a light beige palette for the background.
- Use white or light-colored surfaces to distinguish the input fields and results.
- Use brown tones for primary action buttons and green tones for completed or normal states.

### 6.2 Display Formats

- Display amounts in yen with thousands separators, for example `¥50,000`.
- Display ratios exactly as entered.
- Display headcounts in a format such as `2 people`.

## Japanese labels in the distributed app

The English descriptions above correspond to the following Japanese interface text. Use the Japanese wording when reproducing the distributed app.

| Japanese label or message | Meaning |
|---|---|
| ワリカンアプリ | Warikan App |
| 会計総額と負担区分を入力すると、比率按分・丸め・差額調整まで含めてワリカン額を計算し、そのまま集金状況の管理まで行えます。 | Enter the total bill amount and payment groups to split the bill by ratio, round the amounts, and adjust for any difference. You can then track payments in the same app. |
| ワリカン計算 | Bill Split |
| ワリカン額を計算しました | Split amounts calculated |
| 入力内容を変更すると、計算結果と集金記録はリセットされます。 | Changing the inputs resets the calculation results and collection records. |
| 入力内容を確認してください | Check your inputs |
| SCR-1 ワリカン計算画面 | SCR-1 Bill Split Screen |
| 区分 1 | Group 1 |
| 区分 2 | Group 2 |
| 計算結果 | Calculation Results |
| 差額あり | Difference |
| 集金管理へ進む | Go to Collection Tracking |
| 会計総額は1以上の整数で入力してください。 | Enter a total bill amount of at least 1 as a whole number. |
| 丸め単位は1以上の整数で入力してください。 | Enter a rounding increment of at least 1 as a whole number. |
| 区分名を入力してください。 | Enter a group name. |
| 比率は0より大きい数値で入力してください。 | Enter a ratio greater than 0. |
| 人数は1以上の整数で入力してください。 | Enter a headcount of at least 1 as a whole number. |
| 多め 1 | Higher Share 1 |
| 未集金 | Outstanding |
| 集金済み | Collected |
| 集金済みにする | Mark as Collected |
| 未集金に戻す | Mark as Outstanding |
| 50,000円 | ¥50,000 |
| 2人 | 2 people |
| 会計総額 | Total bill |
| 丸め単位 | Rounding increment |
| 区分名 | Group name |
| 比率 | Ratio |
| 人数 | Headcount |
| 多め | Higher share |
| 普通 | Standard share |
| 少なめ | Lower share |
| 集金管理 | Collection tracking |
