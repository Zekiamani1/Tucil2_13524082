# Octree Voxelization OBJ

## Deskripsi singkat
Ini adalah program voxelization menggunakan struktur data octree yang diimplementasikan dengan strategi divide and conquer. program ini akan mengubah input .obj menjadi voxelized version dari obj itu

## Requirement & instalasi
- Compiler C++ dengan dukungan C++11+ (contoh: `g++`).
- Make (untuk menjalankan perintah build yang sudah disediakan).


## Cara menjalankan
Jalankan perintah berikut di root repository:

```bash
make run
```

Berkas hasil kompilasi berada di `bin/main`.

## Cara pakai
1. Jalankan program
2. Masukkan path relatif terhadap root dari file OBJ.
3. Masukkan nilai `maximum depth` (kedalaman maksimum octree). Kedalaman lebih besar memberi detail voxel lebih tinggi.

## Author
- Nama: Zeki amani
- NIM: 13524082
