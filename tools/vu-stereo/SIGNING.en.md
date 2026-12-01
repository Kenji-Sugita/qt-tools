# Code signing and Screen Recording permission on macOS

VuStereo uses ScreenCaptureKit on macOS 13.x to capture system audio. Launching the app from Finder and retaining Screen Recording permission depend on the app's code signing identity. Use a stable local certificate for development builds as well.

The display name and app bundle name are `VuStereo`. The certificate name remains `vu-stereo Local Code Signing` and the bundle identifier remains `jp.co.sra.vu-stereo` so that existing Screen Recording permissions continue to work.

## Create a local code signing certificate

1. Open Keychain Access.
2. Choose **Keychain Access > Certificate Assistant > Create a Certificate…**
3. Set the name to `vu-stereo Local Code Signing`, **Identity Type** to **Self Signed Root**, and **Certificate Type** to **Code Signing**.
4. Select **Let me override defaults**.
5. Continue through the assistant and save the certificate in the **login** keychain.
6. Select the **login** keychain and locate `vu-stereo Local Code Signing`.
7. Open the certificate, expand **Trust**, and set **When using this certificate** to **Always Trust**.
8. Close the window and enter your macOS password if prompted.

Check the available code signing identities in Terminal:

```bash
security find-identity -v -p codesigning
```

The output should include:

```text
"vu-stereo Local Code Signing"
```

## Build and verify the signature

From a terminal that can see the certificate, change to your VuStereo source directory and build:

```bash
cmake --build build
```

After linking, the `sign_VuStereo` target runs `cmake/sign_app.cmake`. The build fails if it cannot find the named certificate. This prevents accidentally producing an ad-hoc signed app that does not match the Screen Recording permission. A signing failure leaves `VuStereo.app/Contents/MacOS/VuStereo` available for diagnosis and re-signing.

Check the bundle identifier and authority:

```bash
codesign -dvvv build/VuStereo.app 2>&1 | grep -E 'Authority|Signature|Identifier'
```

Expected output includes:

```text
Identifier=jp.co.sra.vu-stereo
Authority=vu-stereo Local Code Signing
```

## Sign after running macdeployqt

`macdeployqt` adds Qt frameworks and plug-ins to an app bundle and updates its contents. Sign the bundle after running the deployment tool. Start with a clean app bundle containing the executable. Rebuild the bundle if signing or an earlier deployment failed partway. Running `macdeployqt` without `VuStereo.app/Contents/MacOS/VuStereo` produces the error `Could not find bundle binary`.

For a distribution build, start by building the application target on its own:

```bash
cmake --build build --target VuStereo
```

From the project directory, deploy Qt and sign the copy of the bundle you intend to distribute:

```bash
macdeployqt path/to/VuStereo.app

codesign --force --deep --timestamp=none \
  --sign "vu-stereo Local Code Signing" \
  path/to/VuStereo.app
```

Check the signature:

```bash
codesign -dvvv path/to/VuStereo.app 2>&1 | grep -E 'Authority|Signature|Identifier'
```

Expected output includes:

```text
Identifier=jp.co.sra.vu-stereo
Authority=vu-stereo Local Code Signing
```

For a stricter check:

```bash
codesign --verify --deep --strict --verbose=2 path/to/VuStereo.app
```

Run `codesign` again whenever you modify the bundle contents.

## Create a disk image with macdeployqt

Sign the app before placing it in the disk image. macOS uses the app's bundle identifier and code signing identity when checking Screen Recording permission.

```bash
macdeployqt path/to/VuStereo.app

codesign --force --deep --timestamp=none \
  --sign "vu-stereo Local Code Signing" \
  path/to/VuStereo.app

codesign --verify --deep --strict --verbose=2 path/to/VuStereo.app

macdeployqt path/to/VuStereo.app -dmg
```

The last command creates `VuStereo.dmg` containing the signed app. You can sign the disk image itself too. For personal use or local distribution, a correctly signed app is sufficient for this permission check. For general distribution, use an Apple Developer ID signature and notarization.

## Transfer a ZIP archive to another Mac

A bundle deployed with `macdeployqt`, signed, then archived as a ZIP has been tested on another Mac.

```bash
macdeployqt path/to/VuStereo.app

codesign --force --deep --timestamp=none \
  --sign "vu-stereo Local Code Signing" \
  path/to/VuStereo.app

codesign --verify --deep --strict --verbose=2 path/to/VuStereo.app

ditto -c -k --keepParent path/to/VuStereo.app VuStereo.zip
```

On the receiving Mac, grant Screen Recording permission at first launch, then quit VuStereo completely and reopen it. Sign the app before archiving it and re-sign if its contents change after extraction. A self-signed certificate suits personal use and local distribution. Use an Apple Developer ID signature and notarization for wider distribution.

## Grant Screen Recording permission on first launch

If the existing permission needs to be reset:

```bash
tccutil reset ScreenCapture jp.co.sra.vu-stereo
killall Finder
```

1. Open `build/VuStereo.app` from Finder.
2. When the Screen Recording prompt appears, open System Settings.
3. Enable **VuStereo** in the Screen Recording list.
4. Quit VuStereo completely.
5. Open `build/VuStereo.app` again from Finder.

Subsequent builds with the same bundle identifier and local certificate should normally retain permission.

## When permission may need to be granted again

You may need to reset or grant permission again if you:

- Change `CFBundleIdentifier` from `jp.co.sra.vu-stereo`.
- Re-create or rename the local signing certificate.
- Build or launch an ad-hoc signed copy.
- Run `tccutil reset ScreenCapture jp.co.sra.vu-stereo`.
- Manually disable Screen Recording permission in System Settings.

## Building from source on someone else's Mac

Each developer can create their own self-signed code signing certificate on their own Mac. They do not need a copy of another developer's certificate. Use the name expected by the build:

```text
vu-stereo Local Code Signing
```

Set the certificate to **Always Trust**, then configure and build as usual:

```bash
cmake -S . -B build
cmake --build build
```

The signing script looks for the certificate by name and fails the build if it cannot find it. Launch the app from Finder, grant Screen Recording permission, quit it completely, and relaunch. Permission is specific to each Mac and may need to be granted again if its certificate is re-created. Self-signing is sufficient for development or personal use. Use Developer ID signing and notarization for public distribution.
