--- server/ptrace.c.orig
+++ server/ptrace.c
@@ -321,6 +321,17 @@
 /* read a long from a thread address space */
 static int read_thread_long( struct thread *thread, void *addr, unsigned long *data )
 {
+#if defined(PT_IO) && (defined(__FreeBSD__) || defined(__FreeBSD_kernel__))
+    /* PT_READ_D only transfers an int, but we need a whole long */
+    struct ptrace_io_desc io = { PIOD_READ_D, addr, data, sizeof(*data) };
+
+    if (ptrace( PT_IO, get_ptrace_pid(thread), (caddr_t)&io, 0 ) == -1 || io.piod_len != sizeof(*data))
+    {
+        file_set_error();
+        return -1;
+    }
+    return 0;
+#endif
     errno = 0;
     *data = ptrace( PTRACE_PEEKDATA, get_ptrace_pid(thread), (caddr_t)addr, 0 );
     if ( *data == -1 && errno)
@@ -342,8 +353,18 @@
         if (read_thread_long( thread, addr, &old_data ) == -1) return -1;
         data = (data & mask) | (old_data & ~mask);
     }
-    if ((res = ptrace( PTRACE_POKEDATA, get_ptrace_pid(thread), (caddr_t)addr, data )) == -1)
-        file_set_error();
+#if defined(PT_IO) && (defined(__FreeBSD__) || defined(__FreeBSD_kernel__))
+    {
+        /* PT_WRITE_D only transfers an int, which silently drops half of each long */
+        struct ptrace_io_desc io = { PIOD_WRITE_D, addr, &data, sizeof(data) };
+
+        res = ptrace( PT_IO, get_ptrace_pid(thread), (caddr_t)&io, 0 );
+        if (res != -1 && io.piod_len != sizeof(data)) res = -1;
+    }
+#else
+    res = ptrace( PTRACE_POKEDATA, get_ptrace_pid(thread), (caddr_t)addr, data );
+#endif
+    if (res == -1) file_set_error();
     return res;
 }
 
