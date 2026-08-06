(function () {
  "use strict";

  function displayCompletion(courseData) {
    window.CourseUI.setText("course-name", courseData.name);
    window.CourseUI.setText("completion-text", "You have successfully completed " + courseData.name + ".");
  }

  function initializePage() {
    window.CourseUI.loadCourseForPage(displayCompletion);
  }

  document.addEventListener("DOMContentLoaded", initializePage);
}());
