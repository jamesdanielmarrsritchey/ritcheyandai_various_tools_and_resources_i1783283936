# Ritchey&AI Browser User Agent Changer i1 v0.1

A Firefox WebExtension that reports a selected browser identity on individual tabs.

## Features

- Enables or disables user-agent modification per tab.
- Reports Firefox, Google Chrome, Microsoft Edge, or a custom user-agent string.
- Includes representative version presets for Firefox, Chrome, and Edge.
- Allows any valid version to be entered manually.
- Reloads the current tab after applying a change.
- Displays the selected browser and major version as a toolbar badge.
- Changes the HTTP `User-Agent` request header.
- Changes JavaScript-visible `navigator.userAgent`, `navigator.appVersion`, and `navigator.vendor` values.
- Restores all affected tabs to Firefox's true user agent from the settings page.
- Removes temporary settings when tabs close.

## Temporary Installation

1. Open Firefox and enter `about:debugging` in the address bar.
2. Select **This Firefox**.
3. Select **Load Temporary Add-on**.
4. Select this project's `manifest.json`.
5. Pin the extension to the toolbar if needed.

## Use

1. Open the target page.
2. Select the extension toolbar icon.
3. Enable the extension for the current tab.
4. Choose Firefox, Chrome, Edge, or Custom.
5. Choose a known version or enter one manually. In Custom mode, enter the complete user-agent string.
6. Select **Apply and Reload**.

## Limitations

Changing a user agent does not change Firefox's actual rendering engine or capabilities. Websites can still detect the true browser through feature tests, Client Hints behaviour, TLS fingerprints, workers, rendering differences, and other signals.

JavaScript executing extremely early may read the true identity before the configuration bridge completes. Web workers are not modified. Firefox internal pages such as `about:` pages cannot be modified by ordinary WebExtensions.
