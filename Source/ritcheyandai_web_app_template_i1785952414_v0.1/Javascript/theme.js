function getPreferredTheme() {
    var savedTheme = localStorage.getItem("ritcheyandai-theme");

    if (savedTheme == "light" || savedTheme == "dark") {
        return savedTheme;
    }

    if (window.matchMedia && window.matchMedia("(prefers-color-scheme: dark)").matches == true) {
        return "dark";
    }

    return "light";
}

function applyTheme(themeName) {
    var themeButton = document.getElementById("theme-switcher");
    var nextThemeName = "dark";

    document.documentElement.setAttribute("data-theme", themeName);
    localStorage.setItem("ritcheyandai-theme", themeName);

    if (themeName == "dark") {
        nextThemeName = "light";
    }

    if (themeButton != null) {
        themeButton.setAttribute("aria-label", "Switch to " + nextThemeName + " mode");
        themeButton.setAttribute("title", "Switch to " + nextThemeName + " mode");
    }
}

function toggleTheme() {
    var currentTheme = document.documentElement.getAttribute("data-theme");

    if (currentTheme == "dark") {
        applyTheme("light");
    } else {
        applyTheme("dark");
    }
}
