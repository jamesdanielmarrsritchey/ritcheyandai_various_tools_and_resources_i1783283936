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

function normalize_browser(browser_value) {
  var cleaned_value = String(browser_value || "").toLowerCase();

  if (cleaned_value == "firefox" || cleaned_value == "chrome" || cleaned_value == "edge" || cleaned_value == "custom") {
    return cleaned_value;
  }

  return false;
}

function get_platform_section(true_user_agent) {
  var match_value = String(true_user_agent || "").match(/Mozilla\/5\.0 \(([^)]+)\)/i);

  if (match_value && match_value[1]) {
    return match_value[1];
  }

  return "X11; Linux x86_64";
}

function get_chromium_platform_section(true_user_agent) {
  var platform_value = get_platform_section(true_user_agent);

  if (/Windows NT/i.test(platform_value) == true) {
    var windows_match = platform_value.match(/Windows NT [0-9.]+(?:; Win64; x64)?/i);
    return windows_match ? windows_match[0] : "Windows NT 10.0; Win64; x64";
  }

  if (/Macintosh|Mac OS X/i.test(platform_value) == true) {
    var mac_match = platform_value.match(/Macintosh; Intel Mac OS X [0-9_]+/i);
    return mac_match ? mac_match[0] : "Macintosh; Intel Mac OS X 10_15_7";
  }

  if (/Android/i.test(platform_value) == true) {
    return platform_value;
  }

  return "X11; Linux x86_64";
}

function build_user_agent(setting_value, true_user_agent) {
  var platform_value;
  var version_value;

  if (!setting_value || setting_value.enabled != true) {
    return String(true_user_agent || "");
  }

  if (setting_value.browser == "custom") {
    return String(setting_value.custom_user_agent || "").trim();
  }

  version_value = setting_value.version;

  if (setting_value.browser == "firefox") {
    platform_value = get_platform_section(true_user_agent);
    return "Mozilla/5.0 (" + platform_value + "; rv:" + version_value + ") Gecko/20100101 Firefox/" + version_value;
  }

  platform_value = get_chromium_platform_section(true_user_agent);

  if (setting_value.browser == "edge") {
    return "Mozilla/5.0 (" + platform_value + ") AppleWebKit/537.36 (KHTML, like Gecko) Chrome/" + version_value + ".0.0.0 Safari/537.36 Edg/" + version_value + ".0.0.0";
  }

  return "Mozilla/5.0 (" + platform_value + ") AppleWebKit/537.36 (KHTML, like Gecko) Chrome/" + version_value + ".0.0.0 Safari/537.36";
}

function get_default_setting() {
  return {
    enabled: false,
    browser: "firefox",
    version: "128.0",
    custom_user_agent: ""
  };
}

function validate_setting(message) {
  var browser_value = normalize_browser(message.browser);
  var version_value = normalize_version(message.version);
  var custom_value = String(message.custom_user_agent || "").trim();

  if (browser_value == false) {
    return { success: false, error: "Choose Firefox, Chrome, Edge, or Custom." };
  }

  if (browser_value == "custom") {
    if (custom_value.length < 8) {
      return { success: false, error: "Enter a complete custom user-agent string." };
    }
  } else if (version_value == false) {
    return { success: false, error: "Enter a version such as 128 or 128.0." };
  }

  return {
    success: true,
    setting: {
      enabled: message.enabled == true,
      browser: browser_value,
      version: version_value == false ? "128.0" : version_value,
      custom_user_agent: custom_value
    }
  };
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
  await browser.storage.session.set({ tab_settings: tab_settings });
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

function get_badge_text(setting_value) {
  if (setting_value.browser == "firefox") { return "F" + String(setting_value.version).split(".")[0]; }
  if (setting_value.browser == "chrome") { return "C" + String(setting_value.version).split(".")[0]; }
  if (setting_value.browser == "edge") { return "E" + String(setting_value.version).split(".")[0]; }
  return "UA";
}

function get_setting_description(setting_value) {
  if (setting_value.browser == "custom") { return "a custom user agent"; }
  return setting_value.browser.charAt(0).toUpperCase() + setting_value.browser.slice(1) + " " + setting_value.version;
}

async function update_action_indicator(tab_id) {
  var tab_setting = tab_settings[String(tab_id)];

  try {
    if (tab_setting && tab_setting.enabled == true) {
      await browser.action.setBadgeText({ tabId: tab_id, text: get_badge_text(tab_setting) });
      await browser.action.setBadgeBackgroundColor({ tabId: tab_id, color: "#2368a2" });
      await browser.action.setTitle({ tabId: tab_id, title: "Reporting " + get_setting_description(tab_setting) + " for this tab" });
    } else {
      await browser.action.setBadgeText({ tabId: tab_id, text: "" });
      await browser.action.setTitle({ tabId: tab_id, title: "User-agent switching is disabled for this tab" });
    }
  } catch (error) {
    // The tab may have closed.
  }
}

async function update_all_action_indicators() {
  var open_tabs = await browser.tabs.query({});
  for (var tab_index = 0; tab_index < open_tabs.length; tab_index++) {
    await update_action_indicator(open_tabs[tab_index].id);
  }
}

function modify_user_agent_header(request_details) {
  var tab_setting;
  var request_headers;
  var header_index;
  var true_user_agent;
  var reported_user_agent;

  if (settings_loaded == false || request_details.tabId < 0) {
    return {};
  }

  tab_setting = tab_settings[String(request_details.tabId)];
  if (!tab_setting || tab_setting.enabled != true) {
    return {};
  }

  request_headers = request_details.requestHeaders || [];
  true_user_agent = navigator.userAgent;

  for (header_index = 0; header_index < request_headers.length; header_index++) {
    if (String(request_headers[header_index].name).toLowerCase() == "user-agent") {
      true_user_agent = request_headers[header_index].value || true_user_agent;
      reported_user_agent = build_user_agent(tab_setting, true_user_agent);
      request_headers[header_index].value = reported_user_agent;
      return { requestHeaders: request_headers };
    }
  }

  reported_user_agent = build_user_agent(tab_setting, true_user_agent);
  request_headers.push({ name: "User-Agent", value: reported_user_agent });
  return { requestHeaders: request_headers };
}

browser.webRequest.onBeforeSendHeaders.addListener(
  modify_user_agent_header,
  { urls: ["<all_urls>"] },
  ["blocking", "requestHeaders"]
);

browser.runtime.onMessage.addListener(function(message, sender) {
  if (!message || typeof message.action != "string") { return false; }

  if (message.action == "get_tab_setting") {
    var requested_tab_id = message.tab_id;
    if ((requested_tab_id === undefined || requested_tab_id === null) && sender.tab) { requested_tab_id = sender.tab.id; }
    return Promise.resolve({ success: true, setting: tab_settings[String(requested_tab_id)] || get_default_setting() });
  }

  if (message.action == "set_tab_setting") {
    return (async function() {
      var tab_id = Number(message.tab_id);
      var validation_result = validate_setting(message);

      if (Number.isInteger(tab_id) == false) { return { success: false, error: "The current tab is unavailable." }; }
      if (validation_result.success != true) { return validation_result; }

      tab_settings[String(tab_id)] = validation_result.setting;
      await save_tab_settings();
      await update_action_indicator(tab_id);
      return { success: true, setting: validation_result.setting };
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
        try { await browser.tabs.reload(affected_tab_ids[tab_index]); } catch (error) {}
      }

      return { success: true, restored_count: affected_tab_ids.length };
    })();
  }

  return false;
});

browser.tabs.onRemoved.addListener(async function(tab_id) {
  if (tab_settings[String(tab_id)] !== undefined) {
    delete tab_settings[String(tab_id)];
    await save_tab_settings();
  }
});

browser.tabs.onCreated.addListener(function(tab) { update_action_indicator(tab.id); });
load_tab_settings();
