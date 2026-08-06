"use strict";

var confirmation_dialog = document.getElementById("confirmation-dialog");

function show_status(message, is_error) {
  var status_element = document.getElementById("status");

  status_element.textContent = message;
  status_element.className = is_error == true ? "status error" : "status";
}

document.getElementById("restore-all").addEventListener("click", function() {
  confirmation_dialog.showModal();
});

confirmation_dialog.addEventListener("close", async function() {
  var response;

  if (confirmation_dialog.returnValue != "confirm") {
    return;
  }

  show_status("Restoring affected tabs...", false);

  try {
    response = await browser.runtime.sendMessage({
      action: "restore_all_tabs"
    });

    if (!response || response.success != true) {
      show_status("The tabs could not be restored.", true);
      return;
    }

    if (response.restored_count == 1) {
      show_status("One tab was returned to Firefox's true version.", false);
    } else {
      show_status(response.restored_count + " tabs were returned to Firefox's true version.", false);
    }
  } catch (error) {
    show_status("The tabs could not be restored.", true);
    console.error(error);
  }
});
