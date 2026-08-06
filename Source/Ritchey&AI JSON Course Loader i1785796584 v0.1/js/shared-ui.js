(function () {
  "use strict";

  function setText(elementId, text) {
    var element = document.getElementById(elementId);
    if (element !== null) {
      element.textContent = text;
    }
  }

  function showElement(elementId) {
    var element = document.getElementById(elementId);
    if (element !== null) {
      element.hidden = false;
    }
  }

  function hideElement(elementId) {
    var element = document.getElementById(elementId);
    if (element !== null) {
      element.hidden = true;
    }
  }

  function showError(message) {
    setText("page-status", message);
    showElement("page-status");
  }

  function clearError() {
    setText("page-status", "");
    hideElement("page-status");
  }

  function connectOfflineFileLoader(onCourseLoaded) {
    var input = document.getElementById("course-file-input");

    if (input === null) {
      return;
    }

    input.addEventListener("change", function () {
      if (input.files.length === 0) {
        return;
      }

      clearError();

      window.CourseData.readFile(input.files[0])
        .then(function (courseData) {
          hideElement("offline-loader");
          onCourseLoaded(courseData);
        })
        .catch(function (error) {
          showError(error.message);
        });
    });
  }

  function loadCourseForPage(onCourseLoaded) {
    clearError();

    window.CourseData.load()
      .then(function (courseData) {
        hideElement("offline-loader");
        onCourseLoaded(courseData);
      })
      .catch(function (error) {
        showError(error.message + " Select course.JSON below to continue in offline file mode.");
        showElement("offline-loader");
      });

    connectOfflineFileLoader(onCourseLoaded);
  }

  window.CourseUI = {
    setText: setText,
    show: showElement,
    hide: hideElement,
    showError: showError,
    loadCourseForPage: loadCourseForPage
  };
}());
