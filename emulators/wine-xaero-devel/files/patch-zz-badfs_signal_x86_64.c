--- dlls/ntdll/unix/signal_x86_64.c.orig
+++ dlls/ntdll/unix/signal_x86_64.c
@@ -2390,6 +2390,25 @@
     struct xcontext context;
     EXCEPTION_RECORD rec = { .ExceptionAddress = (void *)RIP_sig(sigcontext) };
 
+#ifdef __FreeBSD__
+    /* FreeBSD can resume 32-bit code with the 64-bit thread base behind %fs.
+     * sigreturn reloads fsbase from mc_fsbase, so put the TEB32 there and retry. */
+    if (CS_sig(sigcontext) == cs32_sel && amd64_thread_data( data ) &&
+        sigcontext->uc_mcontext.mc_fsbase == (register_t)amd64_thread_data( data )->pthread_teb)
+    {
+        static int reports;
+
+        if (reports < 16)
+        {
+            reports++;
+            MESSAGE( "badfs %04x: fixing fsbase at eip %08x\n",
+                     (int)GetCurrentThreadId(), (unsigned int)RIP_sig(sigcontext) );
+        }
+        sigcontext->uc_mcontext.mc_fsbase = (register_t)(ULONG_PTR)get_wow_teb( data->teb );
+        return;
+    }
+#endif
+
     save_context( data, &context, sigcontext );
 
     switch(TRAP_sig(sigcontext))
