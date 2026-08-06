(function () {
  "use strict";

  function displayAboutCourse(courseData) {
    window.CourseUI.setText("course-name", courseData.name);
    window.CourseUI.setText("course-description", courseData.description);
  }

  function initializePage() {
    window.CourseUI.loadCourseForPage(displayAboutCourse);
  }

  document.addEventListener("DOMContentLoaded", initializePage);
}());
