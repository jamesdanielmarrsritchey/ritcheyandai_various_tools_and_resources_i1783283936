document.addEventListener("DOMContentLoaded", function () {
    var themeButton = document.getElementById("theme-switcher");
    var backToTopButton = document.getElementById("back-to-top");
    var exampleButton = document.getElementById("example-button");
    var hashButton = document.getElementById("hash-button");
    var timeButton = document.getElementById("time-button");
    applyTheme(getPreferredTheme(), getThemeFromUrl() == null);
    if (themeButton != null) { themeButton.addEventListener("click", toggleTheme); }
    if (backToTopButton != null) { backToTopButton.addEventListener("click", backToTop); }
    if (exampleButton != null) { exampleButton.addEventListener("click", runExampleFunction); }
    if (hashButton != null) { hashButton.addEventListener("click", runHashExample); }
    if (timeButton != null) { timeButton.addEventListener("click", displayCurrentDateTime); }
});
