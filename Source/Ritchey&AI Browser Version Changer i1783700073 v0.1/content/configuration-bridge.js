"use strict";

(function() {
  browser.runtime.sendMessage({
    action: "get_tab_setting"
  }).then(function(response) {
    if (!response || response.success != true || !document.documentElement) {
      return;
    }

    document.documentElement.setAttribute(
      "data-firefox-version-reporter",
      JSON.stringify(response.setting)
    );
  }).catch(function() {
    // The extension may be reloading or shutting down.
  });
})();
