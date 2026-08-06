"use strict";

(function() {
  var configuration_attribute = "data-firefox-version-reporter";
  var original_user_agent = navigator.userAgent;
  var original_app_version = navigator.appVersion;

  function get_configuration() {
    var document_element = document.documentElement;
    var raw_configuration;

    if (!document_element) {
      return false;
    }

    raw_configuration = document_element.getAttribute(configuration_attribute);

    if (!raw_configuration) {
      return false;
    }

    try {
      return JSON.parse(raw_configuration);
    } catch (error) {
      return false;
    }
  }

  function replace_firefox_version(value, version) {
    var updated_value = String(value || "");

    updated_value = updated_value.replace(/rv:[0-9]+(?:\.[0-9]+)*/i, "rv:" + version);
    updated_value = updated_value.replace(/Firefox\/[0-9]+(?:\.[0-9]+)*/i, "Firefox/" + version);

    return updated_value;
  }

  function get_reported_value(original_value) {
    var configuration = get_configuration();

    if (!configuration || configuration.enabled != true) {
      return original_value;
    }

    return replace_firefox_version(original_value, configuration.version);
  }

  try {
    Object.defineProperty(Navigator.prototype, "userAgent", {
      configurable: true,
      enumerable: true,
      get: function() {
        return get_reported_value(original_user_agent);
      }
    });

    Object.defineProperty(Navigator.prototype, "appVersion", {
      configurable: true,
      enumerable: true,
      get: function() {
        return get_reported_value(original_app_version);
      }
    });
  } catch (error) {
    // Some pages may lock browser-provided properties before this script runs.
  }
})();
