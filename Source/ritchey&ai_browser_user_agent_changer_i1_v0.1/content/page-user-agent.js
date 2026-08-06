"use strict";

(function() {
  var configuration_attribute = "data-user-agent-switcher";
  var original_user_agent = navigator.userAgent;
  var original_app_version = navigator.appVersion;
  var original_vendor = navigator.vendor;

  function get_configuration() {
    var raw_configuration;
    if (!document.documentElement) { return false; }
    raw_configuration = document.documentElement.getAttribute(configuration_attribute);
    if (!raw_configuration) { return false; }
    try { return JSON.parse(raw_configuration); } catch (error) { return false; }
  }

  function get_platform_section(true_user_agent) {
    var match_value = String(true_user_agent || "").match(/Mozilla\/5\.0 \(([^)]+)\)/i);
    return match_value && match_value[1] ? match_value[1] : "X11; Linux x86_64";
  }

  function get_chromium_platform_section(true_user_agent) {
    var platform_value = get_platform_section(true_user_agent);
    var match_value;

    if (/Windows NT/i.test(platform_value) == true) {
      match_value = platform_value.match(/Windows NT [0-9.]+(?:; Win64; x64)?/i);
      return match_value ? match_value[0] : "Windows NT 10.0; Win64; x64";
    }
    if (/Macintosh|Mac OS X/i.test(platform_value) == true) {
      match_value = platform_value.match(/Macintosh; Intel Mac OS X [0-9_]+/i);
      return match_value ? match_value[0] : "Macintosh; Intel Mac OS X 10_15_7";
    }
    if (/Android/i.test(platform_value) == true) { return platform_value; }
    return "X11; Linux x86_64";
  }

  function build_user_agent(configuration) {
    var platform_value;
    var version_value = configuration.version;

    if (configuration.browser == "custom") { return String(configuration.custom_user_agent || ""); }
    if (configuration.browser == "firefox") {
      platform_value = get_platform_section(original_user_agent);
      return "Mozilla/5.0 (" + platform_value + "; rv:" + version_value + ") Gecko/20100101 Firefox/" + version_value;
    }

    platform_value = get_chromium_platform_section(original_user_agent);
    if (configuration.browser == "edge") {
      return "Mozilla/5.0 (" + platform_value + ") AppleWebKit/537.36 (KHTML, like Gecko) Chrome/" + version_value + ".0.0.0 Safari/537.36 Edg/" + version_value + ".0.0.0";
    }
    return "Mozilla/5.0 (" + platform_value + ") AppleWebKit/537.36 (KHTML, like Gecko) Chrome/" + version_value + ".0.0.0 Safari/537.36";
  }

  function get_reported_user_agent() {
    var configuration = get_configuration();
    if (!configuration || configuration.enabled != true) { return original_user_agent; }
    return build_user_agent(configuration);
  }

  function get_reported_app_version() {
    var reported_user_agent = get_reported_user_agent();
    if (reported_user_agent == original_user_agent) { return original_app_version; }
    return reported_user_agent.replace(/^Mozilla\//i, "");
  }

  function get_reported_vendor() {
    var configuration = get_configuration();
    if (!configuration || configuration.enabled != true) { return original_vendor; }
    if (configuration.browser == "chrome" || configuration.browser == "edge") { return "Google Inc."; }
    if (configuration.browser == "firefox") { return ""; }
    return original_vendor;
  }

  try {
    Object.defineProperty(Navigator.prototype, "userAgent", { configurable: true, enumerable: true, get: get_reported_user_agent });
    Object.defineProperty(Navigator.prototype, "appVersion", { configurable: true, enumerable: true, get: get_reported_app_version });
    Object.defineProperty(Navigator.prototype, "vendor", { configurable: true, enumerable: true, get: get_reported_vendor });
  } catch (error) {}
})();
