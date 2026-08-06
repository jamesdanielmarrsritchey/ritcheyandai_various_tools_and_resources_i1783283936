(function () {
  "use strict";

  function createTextElement(tagName, text) {
    var element = document.createElement(tagName);
    element.textContent = text;
    return element;
  }

  function createList(block) {
    var list = document.createElement(block.ordered === true ? "ol" : "ul");

    block.items.forEach(function (item) {
      list.appendChild(createTextElement("li", item));
    });

    return list;
  }

  function createImage(block) {
    var figure = document.createElement("figure");
    var image = document.createElement("img");

    image.src = block.src;
    image.alt = typeof block.alt === "string" ? block.alt : "";
    figure.appendChild(image);

    if (typeof block.caption === "string" && block.caption.trim() !== "") {
      figure.appendChild(createTextElement("figcaption", block.caption));
    }

    return figure;
  }

  function createReadingBlock(block) {
    if (block.type === "heading") {
      var level = block.level === 3 ? "h3" : "h2";
      return createTextElement(level, block.text);
    }

    if (block.type === "paragraph") {
      return createTextElement("p", block.text);
    }

    if (block.type === "image") {
      return createImage(block);
    }

    if (block.type === "list" && Array.isArray(block.items)) {
      return createList(block);
    }

    if (block.type === "quote") {
      return createTextElement("blockquote", block.text);
    }

    return null;
  }

  function displayReadingMaterial(courseData) {
    var article = document.getElementById("reading-article");

    window.CourseUI.setText("course-name", courseData.name);
    article.replaceChildren();

    courseData.readingMaterial.forEach(function (block) {
      var element = createReadingBlock(block);
      if (element !== null) {
        article.appendChild(element);
      }
    });

    window.CourseUI.show("next-button");
  }

  function initializePage() {
    window.CourseUI.loadCourseForPage(displayReadingMaterial);
  }

  document.addEventListener("DOMContentLoaded", initializePage);
}());
