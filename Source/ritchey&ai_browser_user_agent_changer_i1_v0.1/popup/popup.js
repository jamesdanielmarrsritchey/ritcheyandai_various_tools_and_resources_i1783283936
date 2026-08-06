"use strict";

var current_tab = false;
var version_presets = {
  firefox: ["152.0", "140.0", "128.0", "115.0", "102.0", "91.0", "78.0"],
  chrome: ["149.0", "140.0", "131.0", "120.0", "109.0", "100.0", "90.0"],
  edge: ["149.0", "140.0", "131.0", "120.0", "109.0", "100.0", "90.0"]
};

function show_status(message, is_error) {
  var status_element = document.getElementById("status");
  status_element.textContent = message;
  status_element.className = is_error == true ? "status error" : "status";
}

function get_display_host(url_value) {
  try { return new URL(url_value).hostname || url_value; } catch (error) { return url_value || "Unavailable on this page"; }
}

function get_browser_name(browser_value) {
  if (browser_value == "chrome") { return "Chrome"; }
  if (browser_value == "edge") { return "Edge"; }
  if (browser_value == "custom") { return "a custom user agent"; }
  return "Firefox";
}

function populate_version_presets(browser_value, selected_version) {
  var preset_element = document.getElementById("version-preset");
  var preset_values = version_presets[browser_value] || [];
  preset_element.textContent = "";

  var manual_option = document.createElement("option");
  manual_option.value = "";
  manual_option.textContent = "Manual entry";
  preset_element.appendChild(manual_option);

  for (var version_index = 0; version_index < preset_values.length; version_index++) {
    var option_element = document.createElement("option");
    option_element.value = preset_values[version_index];
    option_element.textContent = preset_values[version_index];
    if (preset_values[version_index] == selected_version) { option_element.selected = true; }
    preset_element.appendChild(option_element);
  }
}

function update_control_visibility() {
  var browser_value = document.getElementById("browser-choice").value;
  document.getElementById("version-controls").hidden = browser_value == "custom";
  document.getElementById("custom-controls").hidden = browser_value != "custom";
  if (browser_value != "custom") {
    populate_version_presets(browser_value, document.getElementById("version").value);
  }
}

async function initialize_popup() {
  var tabs = await browser.tabs.query({ active: true, currentWindow: true });
  var response;

  if (tabs.length < 1) { show_status("The current tab could not be found.", true); return; }
  current_tab = tabs[0];
  document.getElementById("current-host").textContent = get_display_host(current_tab.url);

  response = await browser.runtime.sendMessage({ action: "get_tab_setting", tab_id: current_tab.id });
  if (response && response.success == true) {
    document.getElementById("enabled").checked = response.setting.enabled == true;
    document.getElementById("browser-choice").value = response.setting.browser || "firefox";
    document.getElementById("version").value = response.setting.version || "128.0";
    document.getElementById("custom-user-agent").value = response.setting.custom_user_agent || "";
    update_control_visibility();

    if (response.setting.enabled == true) {
      if (response.setting.browser == "custom") { show_status("Reporting a custom user agent on this tab.", false); }
      else { show_status("Reporting " + get_browser_name(response.setting.browser) + " " + response.setting.version + " on this tab.", false); }
    } else {
      show_status("Using Firefox's true user agent on this tab.", false);
    }
  }
}

document.getElementById("browser-choice").addEventListener("change", update_control_visibility);
document.getElementById("version-preset").addEventListener("change", function() {
  if (this.value != "") { document.getElementById("version").value = this.value; }
});
document.getElementById("version").addEventListener("input", function() {
  populate_version_presets(document.getElementById("browser-choice").value, this.value);
});
document.getElementById("use-current").addEventListener("click", function() {
  document.getElementById("custom-user-agent").value = navigator.userAgent;
});

document.getElementById("apply").addEventListener("click", async function() {
  var response;
  if (!current_tab) { show_status("The current tab is unavailable.", true); return; }

  response = await browser.runtime.sendMessage({
    action: "set_tab_setting",
    tab_id: current_tab.id,
    enabled: document.getElementById("enabled").checked,
    browser: document.getElementById("browser-choice").value,
    version: document.getElementById("version").value,
    custom_user_agent: document.getElementById("custom-user-agent").value
  });

  if (!response || response.success != true) {
    show_status(response && response.error ? response.error : "The setting could not be saved.", true);
    return;
  }

  try { await browser.tabs.reload(current_tab.id); window.close(); }
  catch (error) { show_status("The setting was saved, but this tab could not be reloaded.", true); }
});

document.getElementById("open-options").addEventListener("click", async function() {
  await browser.runtime.openOptionsPage();
  window.close();
});

initialize_popup().catch(function(error) { show_status("The popup could not be initialized.", true); console.error(error); });
