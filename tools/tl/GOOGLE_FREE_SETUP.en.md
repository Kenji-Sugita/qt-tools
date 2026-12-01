# Setting Up Ongoing Use of the Google Cloud Translation Free Tier

Last verified: 2026-06-24

## Overview

As of 2026-06-24, Google Cloud Translation offers a monthly free allowance of up to 500,000 characters for the standard Translation API (NMT).

This guide covers only the ongoing Free Tier. The time-limited Free Trial is outside its scope.

A Google Cloud Billing Account is required even when using the Free Tier.

## Before You Begin

- The Free Tier provides a monthly allowance. Unused amounts do not roll over.
- Usage beyond the free allowance is billed.
- A Billing Account is required to use the Google Cloud Free Tier.
- When creating a Billing Account, you may need to register a payment method such as a credit card.
- The Free Trial is optional and is outside the scope of this guide.

## Setup Steps

1. Set up a Google Cloud account.
2. Create a Billing Account.
3. Create a project for the Translation API.
4. Enable the Cloud Translation API in that project.
5. Create a service account.
6. Grant the service account the Cloud Translation API User role.
7. Save the service account's JSON key.
8. Set `GOOGLE_APPLICATION_CREDENTIALS`.
9. Verify that the setup works with a short text sample.

## Detailed Instructions

### 1. Check the Billing Account

- Verify that billing is enabled.
- If you want to avoid future overage charges, also set up budget alerts.

### 2. Create a Project

Example:

- Project name: `tl-translate`

Enable the Translation API for this project.

### 3. Enable the Cloud Translation API

- Open the project in the Google Cloud Console.
- Go to `APIs & Services`.
- Search for `Cloud Translation API`.
- Click `Enable`.

### 4. Create a Service Account

A service account is a straightforward starting point for CLI use.

- Create a service account.
- Use a name such as `tl-translate-cli`.

### 5. Grant Permissions to the Service Account

This implementation of `tl` uses the following Cloud Translation Advanced API (v3) endpoints:

- `detectLanguage`
- `translateText`

Start by granting the service account the `Cloud Translation API User`
(`roles/cloudtranslate.user`) role.

The `Cloud Translation API Admin` role is unnecessary for routine translation requests.

### 6. Create a JSON Key

For local development, a simple setup is to point an environment variable to the JSON key.

In the Google Cloud Console, do the following:

- Open `IAM & Admin` -> `Service Accounts`.
- Open the service account you created.
- Open the `Keys` tab.
- Select `Add key` -> `Create new key` -> `JSON`.
- Download the JSON key.

The JSON key is a private key. Keep it out of Git.

### 7. Store the Credentials Locally

Example:

```bash
mkdir -p "$HOME/.config/tl"
mv "$HOME/Downloads/downloaded-key.json" \
  "$HOME/.config/tl/google-translation-service-account.json"
chmod 600 "$HOME/.config/tl/google-translation-service-account.json"
```

### 8. Set the Environment Variable

This implementation of `tl` reads `GOOGLE_APPLICATION_CREDENTIALS`.

```bash
export GOOGLE_APPLICATION_CREDENTIALS="$HOME/.config/tl/google-translation-service-account.json"
```

For regular use, add the setting to your shell's configuration file.

Example for zsh:

```bash
echo 'export GOOGLE_APPLICATION_CREDENTIALS="$HOME/.config/tl/google-translation-service-account.json"' >> "$HOME/.zshrc"
```

Example for bash:

```bash
echo 'export GOOGLE_APPLICATION_CREDENTIALS="$HOME/.config/tl/google-translation-service-account.json"' >> "$HOME/.bashrc"
```

Verify the setting:

```bash
echo "$GOOGLE_APPLICATION_CREDENTIALS"
test -r "$GOOGLE_APPLICATION_CREDENTIALS" && echo OK
```

### 9. Check the Local Prerequisite

`tl` uses `/opt/local/bin/openssl` to sign JWTs.

```bash
/opt/local/bin/openssl version
```

If this file is missing, `tl` reports the following error at runtime:

```text
tl: openssl executable not found at /opt/local/bin/openssl
```

### 10. Verify That Translation Works

```bash
cd /path/to/qt-tools/tools/tl
./build/tl "今日は会議があります。"
./build/tl "Please check this file."
```

If the credentials are not configured, `tl` reports the following error:

```text
tl: GOOGLE_APPLICATION_CREDENTIALS is not set
```

### 11. Set Up Billing Alerts to Avoid Unexpected Charges

- Set a budget.
- Configure an alert.
- If needed, configure a notification for when spending approaches the limit.

Note:
Google Cloud budgets are primarily for notifications. Reaching the budget does not automatically stop usage.

### 12. Information Required by the Translation CLI

This implementation of `tl` reads the following values from the JSON key:

- `client_email`
- `private_key`
- `project_id`
- `token_uri`

If `token_uri` is empty, `tl` uses `https://oauth2.googleapis.com/token`.

The local environment requires the following two items:

- `GOOGLE_APPLICATION_CREDENTIALS`
- `/opt/local/bin/openssl`

## Command Examples

The current version of `tl` automatically detects Japanese or English and translates into the other language.

```bash
./build/tl "今日は会議があります。"
```

```bash
echo "Please check this file." | ./build/tl
```

## Pricing and Free Allowance

Terms verified as of 2026-06-24:

- Translation API (NMT): Up to 500,000 characters free per month
- Usage beyond the free allowance: Billed based on usage
- The Free Tier allowance is calculated monthly.
- Unused allowance does not roll over to the next month.

Check Google's official pages for current pricing and any changes to the program.

## Official Pages

- Pricing: https://cloud.google.com/translate/pricing
- Setup: https://docs.cloud.google.com/translate/docs/setup
- IAM roles: https://docs.cloud.google.com/translate/docs/access-control
- Service Account keys: https://docs.cloud.google.com/iam/docs/keys-create-delete
- Product overview: https://cloud.google.com/translate
- Google Cloud Free Tier: https://docs.cloud.google.com/free/docs/free-cloud-features

## Pre-Implementation Checklist

- Has a Billing Account been created?
- Has the Translation API been enabled?
- Has the service account's JSON key been obtained?
- Are charges acceptable if usage exceeds the free allowance?
- Have a budget and alerts been configured?
