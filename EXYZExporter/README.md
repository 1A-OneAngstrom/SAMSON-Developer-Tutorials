# EXYZ Exporter

Write atoms from the caller’s node set to an XYZ file. Start with [SEEXYZExporter](source/SEEXYZExporter.cpp).

Choose **Save selection as** and select the EXYZ format. The first line of the output should equal the number of exported atoms.

[Step-by-step tutorial](https://documentation.samson-connect.net/developers/latest/tutorials/exporting/)

## Example file

Use the `.exyz` suffix to choose the tutorial extension. The first two lines give the atom count and a comment. Each remaining row gives an element symbol and three coordinates in angstroms.

```text
10
SAMSON Export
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
