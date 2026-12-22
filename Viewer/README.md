# Offline viewer

The interactive viewer runs locally in a WebGL 2 browser with DecompressionStream support. The same model ships ready to open as PM1-Model.html in the complete offline edition.

From the repository root, use Python 3.10 or later. No additional Python packages, network connection or local server are needed.

```sh
python Viewer/build.py --check
python Viewer/build.py
```

Then open PM1-Model.html. The first command compares the reconstructed distribution file with its release digest without writing anything. The second creates a file in the project root. In a source-only checkout the return link goes to the project README. If START.html is present, it goes to the collection. The default output path is protected against overwrites. Use --output for another path, or --replace to replace an existing copy.

The template contains the original viewer code, shaders, part table and assembly names. The board texture is stored in board.png. The builder joins mesh-01.bin and mesh-02.bin in order to recover the original gzip stream. Keep both files beside the script. The part order in the template matches the geometry stream. Preserve that order when editing the renderer. The camera studies share the reference head envelope and the original horizontal J50.

Rotate by dragging, use the wheel or pinch to zoom and select a part by clicking it. The drive control moves the carriage. The camera page compares flex lengths, and the dock control illustrates approach and compression. These are visualisations of nominal shapes.

The code is covered by the [MIT licence](../LICENSES/MIT.txt). Hardware data including geometry in the template is covered by [CERN-OHL-P-2.0](../LICENSES/CERN-OHL-P-2.0.txt). See the [project notice](../NOTICE.md).
