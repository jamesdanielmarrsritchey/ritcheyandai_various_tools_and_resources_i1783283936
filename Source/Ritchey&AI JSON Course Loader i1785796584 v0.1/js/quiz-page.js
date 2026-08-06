(function () {
  "use strict";

  var quizQuestions = [];

  function createAnswerOption(questionIndex, answerIndex, answerText) {
    var label = document.createElement("label");
    var input = document.createElement("input");
    var text = document.createElement("span");

    label.className = "answer-option";
    input.type = "radio";
    input.name = "question-" + questionIndex;
    input.value = String(answerIndex);
    text.textContent = answerText;

    label.appendChild(input);
    label.appendChild(text);
    return label;
  }

  function createQuestion(question, questionIndex) {
    var fieldset = document.createElement("fieldset");
    var legend = document.createElement("legend");

    fieldset.className = "question-card";
    legend.textContent = (questionIndex + 1) + ". " + question.question;
    fieldset.appendChild(legend);

    question.answers.forEach(function (answerText, answerIndex) {
      fieldset.appendChild(createAnswerOption(questionIndex, answerIndex, answerText));
    });

    return fieldset;
  }

  function calculateGrade() {
    var correctAnswers = 0;

    quizQuestions.forEach(function (question, questionIndex) {
      var selectedAnswer = document.querySelector('input[name="question-' + questionIndex + '"]:checked');

      if (selectedAnswer !== null && Number(selectedAnswer.value) === question.correctAnswer) {
        correctAnswers += 1;
      }
    });

    return correctAnswers;
  }

  function updateGrade() {
    var correctAnswers = calculateGrade();
    var totalQuestions = quizQuestions.length;
    var percentage = totalQuestions === 0 ? 0 : Math.round((correctAnswers / totalQuestions) * 100);
    var gradePanel = document.getElementById("grade-panel");

    window.CourseUI.setText("grade-text", "Grade: " + correctAnswers + " / " + totalQuestions + " (" + percentage + "%)");

    if (percentage >= 50) {
      gradePanel.classList.add("success");
      window.CourseUI.show("next-button");
    } else {
      gradePanel.classList.remove("success");
      window.CourseUI.hide("next-button");
    }
  }

  function displayQuiz(courseData) {
    var form = document.getElementById("quiz-form");

    quizQuestions = courseData.quiz;
    window.CourseUI.setText("course-name", courseData.name);
    form.replaceChildren();

    quizQuestions.forEach(function (question, questionIndex) {
      form.appendChild(createQuestion(question, questionIndex));
    });

    form.addEventListener("change", updateGrade);
    updateGrade();
  }

  function initializePage() {
    window.CourseUI.loadCourseForPage(displayQuiz);
  }

  document.addEventListener("DOMContentLoaded", initializePage);
}());
