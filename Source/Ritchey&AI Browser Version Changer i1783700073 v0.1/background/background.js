"use strict";

var tab_settings = {};
var settings_loaded = false;

function normalize_version(version_value) {
  var cleaned_value = String(version_value || "").trim();

  if (/^[0-9]+$/.test(cleaned_value) == true) {
    cleaned_value += ".0";
  }

  if (/^[0-9]+(?:\.[0-9]+){1,3}$/.test(cleaned_value) == false) {
    return false;
  }

  return cleaned_value;
}

function replace_firefox_version(user_agent_value, version_value) {
  var updated_user_agent = String(user_agent_value || "");

  updated_user_agent = updated_user_agent.replace(/rv:[0-9]+(?:\.[0-9]+)*/i, "rv:" + version_value);
  updated_user_agent = updated_user_agent.replace(/Firefox\/[0-9]+(?:\.[0-9]+)*/i, "Firefox/" + version_value);

  return updated_user_agent;
}

async function load_tab_settings() {
  try {
    var stored_values = await browser.storage.session.get("tab_settings");

    if (stored_values.tab_settings && typeof stored_values.tab_settings == "object") {
      tab_settings = stored_values.tab_settings;
    }
  } catch (error) {
    console.error("Could not load tab settings.", error);
  }

  settings_loaded = true;
  await remove_closed_tab_settings();
  await update_all_action_indicators();
}

async function save_tab_settings() {
  await browser.storage.session.set({
    tab_settings: tab_settings
  });
}

async function remove_closed_tab_settings() {
  var open_tabs = await browser.tabs.query({});
  var open_tab_ids = {};
  var setting_tab_id;
  var changed = false;

  for (var tab_index = 0; tab_index < open_tabs.length; tab_index++) {
    open_tab_ids[String(open_tabs[tab_index].id)] = true;
  }

  for (setting_tab_id in tab_settings) {
    if (Object.prototype.hasOwnProperty.call(tab_settings, setting_tab_id) == true && open_tab_ids[setting_tab_id] !== true) {
      delete tab_settings[setting_tab_id];
      changed = true;
    }
  }

  if (changed == true) {
    await save_tab_settings();
  }
}

async function update_action_indicator(tab_id) {
  var tab_key = String(tab_id);
  var tab_setting = tab_settings[tab_key];

  try {
    if (tab_setting && tab_setting.enabled == true) {
      var badge_value = String(tab_setting.version).split(".")[0];

      await browser.action.setBadgeText({
        tabId: tab_id,
        text: badge_value
      });
      await browser.action.setBadgeBackgroundColor({
        tabId: tab_id,
        color: "#2368a2"
      });
      await browser.action.setTitle({
        tabId: tab_id,
        title: "Reporting Firefox " + tab_setting.version + " for this tab"
      });
    } else {
      await browser.action.setBadgeText({
        tabId: tab_id,
        text: ""
      });
      await browser.action.setTitle({
        tabId: tab_id,
        title: "Browser Version Changer is disabled for this tab"
      });
    }
  } catch (error) {
    // The tab may have closed while its indicator was being updated.
  }
}

async function update_all_action_indicators() {
  var open_tabs = await browser.tabs.query({});

  for (var tab_index = 0; tab_index < open_tabs.length; tab_index++) {
    await update_action_indicator(open_tabs[tab_index].id);
  }
}

function modify_user_agent_header(request_details) {
  var tab_key;
  var tab_setting;
  var request_headers;
  var header_index;

  if (settings_loaded == false || request_details.tabId < 0) {
    return {};
  }

  tab_key = String(request_details.tabId);
  tab_setting = tab_settings[tab_key];

  if (!tab_setting || tab_setting.enabled != true) {
    return {};
  }

  request_headers = request_details.requestHeaders || [];

  for (header_index = 0; header_index < request_headers.length; header_index++) {
    if (String(request_headers[header_index].name).toLowerCase() == "user-agent") {
      request_headers[header_index].value = replace_firefox_version(
        request_headers[header_index].value,
        tab_setting.version
      );

      return { requestHeaders: request_headers };
    }
  }

  request_headers.push({
    name: "User-Agent",
    value: replace_firefox_version(navigator.userAgent, tab_setting.version)
  });

  return { requestHeaders: request_headers };
}

browser.webRequest.onBeforeSendHeaders.addListener(
  modify_user_agent_header,
  { urls: ["<all_urls>"] },
  ["blocking", "requestHeaders"]
);

browser.runtime.onMessage.addListener(function(message, sender) {
  if (!message || typeof message.action != "string") {
    return false;
  }

  if (message.action == "get_tab_setting") {
    var requested_tab_id = message.tab_id;

    if ((requested_tab_id === undefined || requested_tab_id === null) && sender.tab) {
      requested_tab_id = sender.tab.id;
    }

    return Promise.resolve({
      success: true,
      setting: tab_settings[String(requested_tab_id)] || {
        enabled: false,
        version: "115.0"
      }
    });
  }

  if (message.action == "set_tab_setting") {
    return (async function() {
      var normalized_version = normalize_version(message.version);
      var tab_id = Number(message.tab_id);

      if (Number.isInteger(tab_id) == false || normalized_version == false) {
        return {
          success: false,
          error: "Enter a Firefox version such as 115 or 115.0."
        };
      }

      tab_settings[String(tab_id)] = {
        enabled: message.enabled == true,
        version: normalized_version
      };

      await save_tab_settings();
      await update_action_indicator(tab_id);

      return {
        success: true,
        setting: tab_settings[String(tab_id)]
      };
    })();
  }

  if (message.action == "restore_all_tabs") {
    return (async function() {
      var affected_tab_ids = [];
      var setting_tab_id;

      for (setting_tab_id in tab_settings) {
        if (Object.prototype.hasOwnProperty.call(tab_settings, setting_tab_id) == true && tab_settings[setting_tab_id].enabled == true) {
          affected_tab_ids.push(Number(setting_tab_id));
        }
      }

      tab_settings = {};
      await save_tab_settings();
      await update_all_action_indicators();

      for (var tab_index = 0; tab_index < affected_tab_ids.length; tab_index++) {
        try {
          await browser.tabs.reload(affected_tab_ids[tab_index]);
        } catch (error) {
          // Ignore tabs that close or cannot be reloaded.
        }
      }

      return {
        success: true,
        restored_count: affected_tab_ids.length
      };
    })();
  }

  return false;
});

browser.tabs.onRemoved.addListener(async function(tab_id) {
  var tab_key = String(tab_id);

  if (tab_settings[tab_key] !== undefined) {
    delete tab_settings[tab_key];
    await save_tab_settings();
  }
});

browser.tabs.onCreated.addListener(function(tab) {
  update_action_indicator(tab.id);
});

load_tab_settings();
