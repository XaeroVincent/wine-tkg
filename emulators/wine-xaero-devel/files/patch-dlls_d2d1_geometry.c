--- dlls/d2d1/geometry.c	2026-11-30 22:38:05.185574532 +0000
+++ dlls/d2d1/geometry.c	2026-11-30 22:38:05.242161870 +0000
@@ -1217,6 +1217,10 @@
 
 /* Approximation logic is taken in its entirety from WpfGfx graphics core of
    Windows Presentation Foundation framework, distributed under MIT license. */
+/* Work around an LLVM 19 register coalescer crash when compiling this function. */
+#ifdef __clang__
+__attribute__((optnone))
+#endif
 static int d2d_arc_to_bezier(const D2D_POINT_2F *start_point, const D2D1_ARC_SEGMENT *arc,
         const D2D1_MATRIX_3X2_F *transform, D2D_POINT_2F *points)
 {
