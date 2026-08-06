(function () {
  "use strict";

  var storageKey = "ritchey-ai-json-course-loader-theme";

  function getPreferredTheme() {
    var storedTheme = localStorage.getItem(storageKey);

    if (storedTheme === "light" || storedTheme === "dark") {
      return storedTheme;
    }

    if (window.matchMedia && window.matchMedia("(prefers-color-scheme: dark)").matches) {
      return "dark";
    }

    return "light";
  }

  function applyTheme(theme) {
    document.documentElement.setAttribute("data-theme", theme);
    updateThemeButton(theme);
  }

  function updateThemeButton(theme) {
    var button = document.getElementById("theme-toggle");

    if (button === null) {
      return;
    }

    if (theme === "dark") {
      button.textContent = "Use Light Mode";
      button.setAttribute("aria-label", "Switch to light mode");
    } else {
      button.textContent = "Use Dark Mode";
      button.setAttribute("aria-label", "Switch to dark mode");
    }
  }

  function toggleTheme() {
    var currentTheme = document.documentElement.getAttribute("data-theme");
    var newTheme = currentTheme === "dark" ? "light" : "dark";

    localStorage.setItem(storageKey, newTheme);
    applyTheme(newTheme);
  }

  function initializeTheme() {
    applyTheme(getPreferredTheme());

    var button = document.getElementById("theme-toggle");
    if (button !== null) {
      button.addEventListener("click", toggleTheme);
    }
  }

  applyTheme(getPreferredTheme());
  document.addEventListener("DOMContentLoaded", initializeTheme);
}());
