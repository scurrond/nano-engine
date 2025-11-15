Nano engine or Ngine is a wrapper around the raylib library, providing mainly modern C++ features and leveraging variadic parameter pracks & static functions - this way, you can use what you need wherever you need it.

It emphasises a resource-first approach, with JSON serialization and static resource directory generation via python scripts.

You will need the following to use and build the project:

- raylib built on your machine
- pip (python package manager)
- python available on your path (scripts)
- meson (build system, install through pip)

The engine folder can be included in the root dir of your project & built - this will build a static library. All that is needed is then to include the engine.hpp header in your project.
