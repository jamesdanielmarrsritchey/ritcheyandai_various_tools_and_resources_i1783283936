function updateMenuButtonLabel(button, isOpen) {
    var navigationId = "";
    var menuName = "menu";
    var action = isOpen == true ? "Close" : "Open";
    var label = "";

    if (button == null) {
        return;
    }

    navigationId = button.getAttribute("aria-controls") || "";
    if (navigationId == "footer-navigation") {
        menuName = "footer links";
    } else {
        menuName = "main menu";
    }

    label = action + " " + menuName;
    button.setAttribute("aria-label", label);
    button.setAttribute("title", label);
}

function toggleCollapsibleMenu(buttonId, navigationId) {
    var button = document.getElementById(buttonId);
    var navigation = document.getElementById(navigationId);
    var isExpanded = false;

    if (button == null || navigation == null) {
        return;
    }

    isExpanded = button.getAttribute("aria-expanded") == "true";
    button.setAttribute("aria-expanded", isExpanded == true ? "false" : "true");
    navigation.classList.toggle("is-open", isExpanded == false);
    updateMenuButtonLabel(button, isExpanded == false);
}

function resetMenusForViewport() {
    var buttons = document.querySelectorAll(".mobile-menu-toggle");
    var navigations = document.querySelectorAll(".collapsible-navigation");
    var i = 0;

    if (window.innerWidth > 700) {
        for (i = 0; i < buttons.length; i++) {
            buttons[i].setAttribute("aria-expanded", "false");
            updateMenuButtonLabel(buttons[i], false);
        }

        for (i = 0; i < navigations.length; i++) {
            navigations[i].classList.remove("is-open");
        }
    }
}
