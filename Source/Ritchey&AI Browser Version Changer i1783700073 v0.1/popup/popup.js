"use strict";

var current_tab = false;

function show_status(message, is_error) {
  var status_element = document.getElementById("status");

  status_element.textContent = message;
  status_element.className = is_error == true ? "status error" : "status";
}

function get_display_host(url_value) {
  try {
    return new URL(url_value).hostname || url_value;
  } catch (error) {
    return url_value || "Unavailable on this page";
  }
}

async function initialize_popup() {
  var tabs = await browser.tabs.query({ active: true, currentWindow: true });
  var response;

  if (tabs.length < 1) {
    show_status("The current tab could not be found.", true);
    return;
  }

  current_tab = tabs[0];
  document.getElementById("current-host").textContent = get_display_host(current_tab.url);

  response = await browser.runtime.sendMessage({
    action: "get_tab_setting",
    tab_id: current_tab.id
  });

  if (response && response.success == true) {
    document.getElementById("enabled").checked = response.setting.enabled == true;
    document.getElementById("version").value = response.setting.version || "115.0";

    if (response.setting.enabled == true) {
      show_status("Reporting Firefox " + response.setting.version + " on this tab.", false);
    } else {
      show_status("Using Firefox's true version on this tab.", false);
    }
  }
}

document.getElementById("apply").addEventListener("click", async function() {
  var response;

  if (!current_tab) {
    show_status("The current tab is unavailable.", true);
    return;
  }

  response = await browser.runtime.sendMessage({
    action: "set_tab_setting",
    tab_id: current_tab.id,
    enabled: document.getElementById("enabled").checked,
    version: document.getElementById("version").value
  });

  if (!response || response.success != true) {
    show_status(response && response.error ? response.error : "The setting could not be saved.", true);
    return;
  }

  try {
    await browser.tabs.reload(current_tab.id);
    window.close();
  } catch (error) {
    show_status("The setting was saved, but this tab could not be reloaded.", true);
  }
});

document.getElementById("open-options").addEventListener("click", async function() {
  await browser.runtime.openOptionsPage();
  window.close();
});

initialize_popup().catch(function(error) {
  show_status("The popup could not be initialized.", true);
  console.error(error);
});
