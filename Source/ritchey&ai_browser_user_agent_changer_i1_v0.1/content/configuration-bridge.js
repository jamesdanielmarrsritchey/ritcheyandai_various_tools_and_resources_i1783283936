"use strict";

(function() {
  browser.runtime.sendMessage({ action: "get_tab_setting" }).then(function(response) {
    if (!response || response.success != true || !document.documentElement) { return; }
    document.documentElement.setAttribute("data-user-agent-switcher", JSON.stringify(response.setting));
  }).catch(function() {});
})();
