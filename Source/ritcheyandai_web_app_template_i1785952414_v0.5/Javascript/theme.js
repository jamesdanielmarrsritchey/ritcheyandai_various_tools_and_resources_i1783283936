function getThemeFromUrl() {
    var parameters = new URLSearchParams(window.location.search);
    var themeName = parameters.get("theme");

    if (themeName == "light" || themeName == "dark") {
        return themeName;
    }

    return null;
}

function getTimeBasedTheme() {
    var currentHour = new Date().getHours();

    if (currentHour >= 7 && currentHour < 19) {
        return "light";
    }

    return "dark";
}

function getPreferredTheme() {
    var urlTheme = getThemeFromUrl();

    if (urlTheme != null) {
        return urlTheme;
    }

    return getTimeBasedTheme();
}

function updateInternalThemeLinks(themeName) {
    var links = document.querySelectorAll("a[href]");
    var currentUrl = new URL(window.location.href);
    var i = 0;

    for (i = 0; i < links.length; i++) {
        var rawHref = links[i].getAttribute("href");

        if (rawHref == null || rawHref.indexOf("#") == 0 || rawHref.indexOf("mailto:") == 0 || rawHref.indexOf("tel:") == 0 || rawHref.indexOf("javascript:") == 0) {
            continue;
        }

        var linkUrl = new URL(rawHref, currentUrl);

        if (linkUrl.origin == currentUrl.origin && linkUrl.protocol == currentUrl.protocol) {
            linkUrl.searchParams.set("theme", themeName);
            links[i].setAttribute("href", linkUrl.href);
        }
    }
}

function updateCurrentUrlTheme(themeName) {
    var currentUrl = new URL(window.location.href);
    currentUrl.searchParams.set("theme", themeName);
    window.history.replaceState(null, "", currentUrl.href);
}

function applyTheme(themeName, updateUrl) {
    var themeButton = document.getElementById("theme-switcher");
    var nextThemeName = "dark";

    document.documentElement.setAttribute("data-theme", themeName);

    if (themeName == "dark") {
        nextThemeName = "light";
    }

    if (updateUrl == true) {
        updateCurrentUrlTheme(themeName);
    }

    updateInternalThemeLinks(themeName);

    if (themeButton != null) {
        themeButton.setAttribute("aria-label", "Switch to " + nextThemeName + " mode");
        themeButton.setAttribute("title", "Switch to " + nextThemeName + " mode");
    }
}

function toggleTheme() {
    var currentTheme = document.documentElement.getAttribute("data-theme");

    if (currentTheme == "dark") {
        applyTheme("light", true);
    } else {
        applyTheme("dark", true);
    }
}
