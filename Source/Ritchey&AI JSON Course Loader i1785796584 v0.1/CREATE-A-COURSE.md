# Create a Course for Ritchey&AI JSON Course Loader

Copy the prompt below into an AI system. Complete the three fields at the bottom before submitting it. Attach any source files first when the course should be based on lecture notes, readings, handouts, or other material.

## AI Prompt

Create a valid `course.JSON` file for Ritchey&AI JSON Course Loader.

Return JSON only. Do not use a Markdown code fence. Do not include an explanation before or after the JSON.

The top-level JSON object must contain these values:

- `name`: A non-empty string containing the course name.
- `description`: A concise description shown on the course start and about pages.
- `readingMaterial`: An array of course content blocks in display order.
- `quiz`: An array containing one or more multiple-choice questions.

The reading material should form one detailed, coherent article suitable for self-paced learning. Explain the topic clearly and ensure every quiz answer is supported by the reading material. Avoid trick questions.

Use only these reading-material block formats:

Heading:

```json
{
  "type": "heading",
  "level": 2,
  "text": "Heading text"
}
```

Supported heading levels are `2` and `3`.

Paragraph:

```json
{
  "type": "paragraph",
  "text": "Paragraph text"
}
```

Image:

```json
{
  "type": "image",
  "src": "assets/example.jpg",
  "alt": "A useful description of the image.",
  "caption": "Optional caption text."
}
```

Only include image blocks when suitable image files are available or will be created separately. Use relative paths beginning with `assets/`. Do not embed images in the JSON.

List:

```json
{
  "type": "list",
  "ordered": false,
  "items": [
    "First item",
    "Second item"
  ]
}
```

Set `ordered` to `true` for a numbered list and `false` for a bullet list.

Quote or emphasized statement:

```json
{
  "type": "quote",
  "text": "Quoted or emphasized text"
}
```

Each quiz question must use this format:

```json
{
  "question": "Question text",
  "answers": [
    "First answer",
    "Second answer",
    "Third answer",
    "Fourth answer"
  ],
  "correctAnswer": 1
}
```

`correctAnswer` is the zero-based position of the correct answer. `0` means the first answer, `1` means the second answer, and so on. Each question must have exactly one correct answer. Normally provide four answer choices.

Before returning the JSON, verify that:

- The JSON is valid and uses double quotes.
- There are no trailing commas.
- All four required top-level values are present.
- Every correct-answer index points to an existing answer.
- Every correct answer is clearly supported by the reading material.
- Attached files are used accurately when the user indicates that they should be used.
- No unsupported HTML, scripts, certificates, or external dependencies are included.

### User Course Request

Course name: [ENTER COURSE NAME]

Course topic: [ENTER COURSE TOPIC AND ANY SPECIFIC REQUIREMENTS]

Use attached files to create the course materials: [YES OR NO. IF YES, EXPLAIN WHICH FILES OR PARTS TO USE]

## Saving and Launching the Course

1. Save the AI-produced JSON as exactly `course.JSON`.
2. Place `course.JSON` in the main Ritchey&AI JSON Course Loader folder, beside `index.html`.
3. Put any image files referenced by the JSON in the `assets` folder.
4. Optionally save another copy in the `courses` folder under a descriptive filename for later use.
5. Open `index.html` to launch the course. When direct local opening is blocked by browser file restrictions, select `course.JSON` using the file chooser shown on the page.
6. For automatic local loading, open a terminal in the website folder, run `python3 -m http.server 8000`, and visit `http://localhost:8000/`.
