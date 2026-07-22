# 🎨 Qt Paint

A lightweight desktop paint application built using **C++** and **Qt Widgets**. Inspired by Microsoft Paint, this project demonstrates event-driven programming, custom graphics rendering, file handling, and GUI development using the Qt framework.

---

## 📸 Preview

> *(Add screenshots here once the project is complete.)*

| Main Window | Drawing |
|-------------|---------|
| ![](screenshots/main.png) | ![](screenshots/drawing.png) |

---

## ✨ Features

- ✏️ Pencil tool
- 🧽 Eraser
- 📏 Line tool
- 🟥 Rectangle tool
- ⭕ Ellipse tool
- 🎨 Color picker
- 📐 Adjustable brush size
- ↩️ Undo / Redo
- 📂 Open PNG, JPG, BMP images
- 💾 Save drawings
- 🗑️ Clear canvas
- 🖱️ Live shape preview while drawing
- 🖼️ Automatically expanding canvas
- 🖨️ Print support *(optional)*

---

## 🛠️ Built With

- **Language:** C++17
- **Framework:** Qt 6 Widgets
- **Build System:** CMake
- **IDE:** Qt Creator

---

## 📁 Project Structure

```
PaintProject/
│
├── main.cpp
├── mainwindow.h
├── mainwindow.cpp
├── paintcanvas.h
├── paintcanvas.cpp
├── CMakeLists.txt
└── README.md
```

---

## 🚀 Getting Started

### Requirements

- Qt 6.5+
- CMake 3.19+
- C++17 compatible compiler

### Clone

```bash
git clone https://github.com/yourusername/QtPaint.git
cd QtPaint
```

### Build

```bash
mkdir build
cd build

cmake ..
cmake --build .
```

Or simply open the project in **Qt Creator** and click **Run**.

---

## 🎮 Usage

### Tools

| Tool | Shortcut |
|------|----------|
| Pencil | P |
| Eraser | E |
| Line | L |
| Rectangle | R |
| Ellipse | O |

### File

- New
- Open
- Save
- Save As
- Print

### Edit

- Undo
- Redo
- Clear Canvas

---

## 🧠 Implementation

The drawing surface is implemented using a `QImage`, allowing all drawing operations to occur off-screen before being rendered onto the widget.

Mouse events are used to implement freehand drawing and geometric shapes:

- `mousePressEvent()`
- `mouseMoveEvent()`
- `mouseReleaseEvent()`

Rendering is performed using **QPainter**, with anti-aliasing enabled for smoother output.

Undo and redo functionality is implemented using image snapshots stored in stacks.

---

## 📚 Concepts Demonstrated

- Object-Oriented Programming
- Qt Widgets
- Event-driven Programming
- Custom Painting using `QPainter`
- Mouse Event Handling
- File I/O
- Image Processing
- Undo/Redo State Management
- Signals & Slots
- CMake Project Organization

---

## 📈 Future Improvements

- Bucket Fill Tool
- Spray Paint
- Text Tool
- Polygon Tool
- Color Palette
- Zoom
- Selection Tool
- Layers
- Image Filters
- Keyboard Shortcut Customization
- Dark Theme

---

## 📄 License

This project is released under the MIT License.

---

## 👤 Author

**Prabuddha Pal**

GitHub: https://github.com/prabuddha34

---

⭐ If you found this project useful, consider giving it a star.
