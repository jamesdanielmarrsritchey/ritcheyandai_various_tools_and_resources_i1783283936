# Tutorial

Welcome to the Markdown Website. This website loads Markdown (`.md`) files and converts them into HTML automatically based on the `page` parameter in the URL.

For example:

```
?page=home
```

loads:

```
Home.md
```

Likewise,

```
?page=about
```

loads:

```
About.md
```

If no page is specified, the website automatically redirects to the Home page.

---

# Editing index.html

Most website customization can be done by editing a few JavaScript variables near the top of `index.html`.

## Changing the Site Name

Locate:

```javascript
var siteName = "My Markdown Site";
```

Change the value to whatever you would like your website to be called.

Example:

```javascript
var siteName = "Example Website";
```

The site name is automatically displayed:

* In the page header
* In the copyright footer

---

## Editing the Navigation Menu

Locate:

```javascript
var menuLinks = [
    { label: "Home", page: "home" },
    { label: "About", page: "about" }
];
```

Each object creates one menu item.

Example:

```javascript
var menuLinks = [
    { label: "Home", page: "home" },
    { label: "About", page: "about" },
    { label: "Tutorial", page: "tutorial" },
    { label: "Downloads", page: "downloads" },
    { label: "Contact", page: "contact" }
];
```

The `label` is the text shown in the menu.

The `page` value determines which Markdown file will be loaded.

For example:

```
?page=tutorial
```

loads

```
Tutorial.md
```

---

# Creating Pages

Every page is simply a Markdown file.

Examples:

```
Home.md
About.md
Tutorial.md
Downloads.md
Contact.md
```

The filename should begin with a capital letter because the website converts:

```
?page=home
```

into

```
Home.md
```

Likewise,

```
?page=downloads
```

becomes

```
Downloads.md
```

---

# Supported Markdown

Below are examples of every Markdown feature currently supported by the website.

Each section first shows the Markdown source exactly as you would write it.

Immediately afterwards is the rendered result.

---

# Headings

Markdown:

```
# Heading 1

## Heading 2

### Heading 3

#### Heading 4

##### Heading 5

###### Heading 6
```

Rendered:

# Heading 1

## Heading 2

### Heading 3

#### Heading 4

##### Heading 5

###### Heading 6

---

# Bold

Markdown:

```
**Bold Text**
```

Rendered:

**Bold Text**

---

# Italic

Markdown:

```
*Italic Text*
```

Rendered:

*Italic Text*

---

# Bold + Italic

Markdown:

```
***Bold Italic***
```

Rendered:

***Bold Italic***

---

# Strikethrough

Markdown:

```
~~Deleted Text~~
```

Rendered:

~~Deleted Text~~

---

# Underlined Text

The website supports HTML underlining.

Markdown:

```
<u>Underlined Text</u>
```

Rendered:

<u>Underlined Text</u> 

---

# Paragraphs

Markdown:

```
This is the first paragraph.

This is the second paragraph.
```

Rendered:

This is the first paragraph.

This is the second paragraph.

---

# Horizontal Rule

Markdown:

```
---
```

Rendered:

---

# Unordered Lists

Markdown:

```
- Apple
- Orange
- Banana
```

Rendered:

* Apple
* Orange
* Banana

---

# Nested Lists

Markdown:

```
- Animals
  - Dog
  - Cat
    - Persian
    - Siamese
- Plants
```

Rendered:

* Animals

  * Dog
  * Cat

    * Persian
    * Siamese
* Plants

---

# Numbered Lists

Markdown:

```
1. First
2. Second
3. Third
```

Rendered:

1. First
2. Second
3. Third

---

# Block Quotes

Markdown:

```
> This is a quotation.
```

Rendered:

> This is a quotation.

---

# Inline Code

Markdown:

```
`var number = 5;`
```

Rendered:

`var number = 5;`

---

# Code Blocks

Markdown:

````text
```
function hello() {
    return true;
}
```
````

Rendered:

```
function hello() {
    return true;
}
```

---

# Links

Markdown:

```
[Example Website](https://example.com)
```

Rendered:

[Example Website](https://example.com)

---

# Images

Markdown:

```
![Example Image](images/example.png)
```

Rendered:

![Example Image](images/example.png)

---

# Tables

Markdown:

```
| Name | Age | Country |
|------|-----|---------|
| Alice | 30 | Canada |
| Bob | 27 | USA |
| Charlie | 41 | UK |
```

Rendered:

| Name    | Age | Country |
| ------- | --- | ------- |
| Alice   | 30  | Canada  |
| Bob     | 27  | USA     |
| Charlie | 41  | UK      |

---

# Combining Formatting

Markdown:

```
This sentence contains **bold**, *italic*, ~~strikethrough~~, `code`, and a [link](https://example.com).
```

Rendered:

This sentence contains **bold**, *italic*, ~~strikethrough~~, `code`, and a [link](https://example.com).

---

# Missing Pages

If the requested page cannot be found, or if the Markdown file is empty, the website displays a 404 page.

For example:

```
?page=thispagedoesnotexist
```

will display:

```
404. Page not found.

The resource you're looking for may have been moved, might have been deleted, or didn't exist in the first place.
```

---

# Theme

The button above the page header switches between the light and dark themes.

The selected theme is automatically remembered for future visits using your browser's local storage.

---

# Summary

To add a new page:

1. Create a new Markdown file.
2. Save it with a capitalized filename such as `Downloads.md`.
3. Add a menu entry to the `menuLinks` array if desired.
4. Visit the page using:

```
?page=downloads
```

That's all that is required to add new pages to the website.
