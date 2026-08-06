(function () {
  "use strict";

  function displayCourseOverview(courseData) {
    window.CourseUI.setText("course-name", courseData.name);
    window.CourseUI.setText("course-description", courseData.description);
    window.CourseUI.show("start-course-button");
  }

  function initializePage() {
    window.CourseUI.loadCourseForPage(displayCourseOverview);
  }

  document.addEventListener("DOMContentLoaded", initializePage);
}());
