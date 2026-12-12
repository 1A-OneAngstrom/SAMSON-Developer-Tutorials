# EXYZ Importer

Parse a single XYZ frame and attach it to the requested folder. Start with [SEEXYZImporter](source/SEEXYZImporter.cpp).

Import [the example structure](1yrf.exyz), then try an incomplete atom row. The importer should reject the incomplete file before adding a model.

[Step-by-step tutorial](https://documentation.samson-connect.net/developers/latest/tutorials/importing/)

## Example file

Use the `.exyz` suffix to choose the tutorial extension. The first two lines give the atom count and a comment. Each remaining row gives an element symbol and three coordinates in angstroms.

```text
10
Model name
C -6.644 9.967 5.557
C -7.934 9.831 4.773
C -7.934 10.816 3.617
C -8.098 8.407 4.266
N -7.404 9.603 7.84
C -6.46 9.161 6.834
C -5.09 9.488 7.383
O -5.008 10.375 8.245
H -8.382 9.481 7.521
H -7.182 10.599 8.021
```
