document.addEventListener("DOMContentLoaded", function () {
    var themeButton = document.getElementById("theme-switcher");
    var backToTopButton = document.getElementById("back-to-top");
    var exampleButton = document.getElementById("example-button");

    applyTheme(getPreferredTheme(), getThemeFromUrl() == null);

    if (themeButton != null) {
        themeButton.addEventListener("click", toggleTheme);
    }

    if (backToTopButton != null) {
        backToTopButton.addEventListener("click", backToTop);
    }

    if (exampleButton != null) {
        exampleButton.addEventListener("click", runExampleFunction);
    }
});
