# Ritchey&AI Browser Version Changer i1783700073

Ritchey&AI Browser Version Changer i1783700073 is a Firefox WebExtension that temporarily reports a selected Firefox version on individual tabs.

## Features

- Enables or disables user-agent modification per tab.
- Accepts Firefox versions such as `115` or `115.0`.
- Reloads the current tab after applying a change.
- Displays the enabled version as a toolbar badge.
- Changes the HTTP `User-Agent` request header.
- Changes JavaScript-visible `navigator.userAgent` and `navigator.appVersion` values.
- Includes a settings-page control that restores all affected tabs to Firefox's true version.
- Removes a tab's temporary setting when the tab closes.

## Temporary Installation for Testing

1. Open Firefox.
2. Enter `about:debugging` in the address bar.
3. Select **This Firefox**.
4. Select **Load Temporary Add-on**.
5. Browse to this extension's folder and select `manifest.json`.
6. Pin the extension to the toolbar if necessary.

Temporary extensions are removed when Firefox closes.

## Use

1. Open the page that needs a different reported Firefox version.
2. Select the extension's toolbar icon.
3. Enable **Enabled for this tab**.
4. Enter the version to report.
5. Select **Apply and Reload**.

To restore every affected tab, open **Extension Settings** from the popup and select **Return All Tabs to Firefox's True Version**.

## Limitations

This extension changes reported identity values. It does not make a current Firefox installation behave like an older Firefox release. Websites may still identify the true browser through feature detection, rendering differences, TLS behaviour, workers, or other browser characteristics.

JavaScript running extremely early in page startup may read the true value before the tab configuration bridge finishes. Web workers are not currently modified.

Firefox internal pages, such as `about:` pages, cannot be modified by ordinary WebExtensions.
