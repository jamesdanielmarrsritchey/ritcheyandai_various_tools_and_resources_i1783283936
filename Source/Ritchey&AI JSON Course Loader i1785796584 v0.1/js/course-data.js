(function () {
  "use strict";

  var courseFilePath = "course.JSON";
  var storageKey = "ritchey-ai-json-course-loader-course-data";

  function validateCourseData(courseData) {
    if (courseData === null || typeof courseData !== "object") {
      throw new Error("The course file must contain a JSON object.");
    }

    if (typeof courseData.name !== "string" || courseData.name.trim() === "") {
      throw new Error("The course file requires a non-empty name.");
    }

    if (typeof courseData.description !== "string") {
      throw new Error("The course file requires a description.");
    }

    if (!Array.isArray(courseData.readingMaterial)) {
      throw new Error("The readingMaterial value must be an array.");
    }

    if (!Array.isArray(courseData.quiz) || courseData.quiz.length === 0) {
      throw new Error("The quiz value must contain at least one question.");
    }

    return courseData;
  }

  function saveCourseData(courseData) {
    localStorage.setItem(storageKey, JSON.stringify(courseData));
  }

  function getSavedCourseData() {
    var savedData = localStorage.getItem(storageKey);

    if (savedData === null) {
      return null;
    }

    try {
      return validateCourseData(JSON.parse(savedData));
    } catch (error) {
      localStorage.removeItem(storageKey);
      return null;
    }
  }

  function fetchCourseData() {
    return fetch(courseFilePath, { cache: "no-store" })
      .then(function (response) {
        if (response.ok !== true) {
          throw new Error("Unable to load " + courseFilePath + ".");
        }

        return response.json();
      })
      .then(function (courseData) {
        var validCourseData = validateCourseData(courseData);
        saveCourseData(validCourseData);
        return validCourseData;
      });
  }

  function loadCourseData() {
    return fetchCourseData().catch(function () {
      var savedCourseData = getSavedCourseData();

      if (savedCourseData !== null) {
        return savedCourseData;
      }

      throw new Error("Course data could not be loaded automatically.");
    });
  }

  function readCourseFile(file) {
    return new Promise(function (resolve, reject) {
      var reader = new FileReader();

      reader.addEventListener("load", function () {
        try {
          var courseData = validateCourseData(JSON.parse(reader.result));
          saveCourseData(courseData);
          resolve(courseData);
        } catch (error) {
          reject(error);
        }
      });

      reader.addEventListener("error", function () {
        reject(new Error("The selected course file could not be read."));
      });

      reader.readAsText(file);
    });
  }

  window.CourseData = {
    load: loadCourseData,
    readFile: readCourseFile,
    validate: validateCourseData
  };
}());
