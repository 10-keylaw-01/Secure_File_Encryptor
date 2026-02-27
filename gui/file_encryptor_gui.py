#!/usr/bin/env python3
import tkinter as tk
from tkinter import filedialog, messagebox, ttk
import subprocess
import os
import sys
import platform

class FileEncryptor:
    def __init__(self, root):
        self.root = root
        self.root.title("Secure File Encryptor")
        self.root.geometry("600x250")
        self.root.resizable(False, False)
        
        # Set icon if available (optional)
        try:
            self.root.iconbitmap(default='icon.ico')
        except:
            pass
        
        self.input_path = tk.StringVar()
        self.output_path = tk.StringVar()
        self.password = tk.StringVar()
        self.crypto_bin = self._find_crypto_bin()
        
        self._build_ui()
        
        # Center window on screen
        self._center_window()
    
    def _center_window(self):
        self.root.update_idletasks()
        width = self.root.winfo_width()
        height = self.root.winfo_height()
        x = (self.root.winfo_screenwidth() // 2) - (width // 2)
        y = (self.root.winfo_screenheight() // 2) - (height // 2)
        self.root.geometry(f'{width}x{height}+{x}+{y}')
    
    def _find_crypto_bin(self):
        # Determine executable name based on platform
        if platform.system() == "Windows":
            exe_name = "crypto_engine.exe"
        else:
            exe_name = "crypto_engine"
        
        # Check common locations
        paths = [
            os.path.join("build", "bin", exe_name),
            os.path.join("build", exe_name),
            os.path.join(".", exe_name),
            os.path.join("..", "build", "bin", exe_name),
            os.path.join("..", "build", exe_name),
        ]
        
        for path in paths:
            if os.path.exists(path):
                return os.path.abspath(path)
        
        return None
    
    def _build_ui(self):
        main_frame = ttk.Frame(self.root, padding="10")
        main_frame.grid(row=0, column=0, sticky=(tk.W, tk.E, tk.N, tk.S))
        
        # Input file
        ttk.Label(main_frame, text="Input File:").grid(row=0, column=0, sticky=tk.W, pady=5)
        ttk.Entry(main_frame, textvariable=self.input_path, width=50).grid(row=0, column=1, padx=5, pady=5)
        ttk.Button(main_frame, text="Browse...", command=self._select_input).grid(row=0, column=2, padx=5, pady=5)
        
        # Output file
        ttk.Label(main_frame, text="Output File:").grid(row=1, column=0, sticky=tk.W, pady=5)
        ttk.Entry(main_frame, textvariable=self.output_path, width=50).grid(row=1, column=1, padx=5, pady=5)
        ttk.Button(main_frame, text="Browse...", command=self._select_output).grid(row=1, column=2, padx=5, pady=5)
        
        # Password
        ttk.Label(main_frame, text="Password:").grid(row=2, column=0, sticky=tk.W, pady=5)
        password_entry = ttk.Entry(main_frame, textvariable=self.password, show="*", width=50)
        password_entry.grid(row=2, column=1, padx=5, pady=5)
        
        # Buttons
        button_frame = ttk.Frame(main_frame)
        button_frame.grid(row=3, column=0, columnspan=3, pady=20)
        
        self.encrypt_btn = ttk.Button(button_frame, text="🔒 Encrypt", 
                                      command=lambda: self._run("enc"), width=15)
        self.encrypt_btn.pack(side=tk.LEFT, padx=5)
        
        self.decrypt_btn = ttk.Button(button_frame, text="🔓 Decrypt", 
                                      command=lambda: self._run("dec"), width=15)
        self.decrypt_btn.pack(side=tk.LEFT, padx=5)
        
        # Status bar
        self.status = ttk.Label(self.root, text="Ready", relief=tk.SUNKEN, anchor=tk.W)
        self.status.grid(row=1, column=0, sticky=(tk.W, tk.E))
        
        # Configure grid weights
        self.root.columnconfigure(0, weight=1)
        self.root.rowconfigure(0, weight=1)
    
    def _select_input(self):
        path = filedialog.askopenfilename(title="Select file to encrypt/decrypt")
        if path:
            self.input_path.set(path)
            # Auto-suggest output
            if not self.output_path.get():
                base, ext = os.path.splitext(path)
                if ext == '.encrypted':
                    self.output_path.set(base)
                else:
                    self.output_path.set(f"{path}.encrypted")
    
    def _select_output(self):
        path = filedialog.asksaveasfilename(title="Save as...")
        if path:
            self.output_path.set(path)
    
    def _run(self, mode):
        if not self._validate_inputs():
            return
        
        if not self.crypto_bin:
            messagebox.showerror("Error", 
                "Crypto engine not found!\n\n"
                "Please build the C++ program first:\n"
                "1. Open terminal in VS Code\n"
                "2. Run: mkdir build && cd build\n"
                "3. Run: cmake ..\n"
                "4. Run: make (or cmake --build . on Windows)")
            return
        
        cmd = [self.crypto_bin, mode, 
               self.input_path.get(), 
               self.output_path.get(), 
               self.password.get()]
        
        # Disable buttons while processing
        self.encrypt_btn.config(state=tk.DISABLED)
        self.decrypt_btn.config(state=tk.DISABLED)
        self.status.config(text="Processing... ⏳")
        self.root.update()
        
        try:
            result = subprocess.run(cmd, capture_output=True, text=True, timeout=120)
            
            if result.returncode == 0:
                self.status.config(text="✅ Success!")
                messagebox.showinfo("Success", f"File {mode}rypted successfully!")
            else:
                error = result.stderr.strip() or "Unknown error"
                self.status.config(text="❌ Failed")
                messagebox.showerror("Error", f"Operation failed:\n{error}")
        except subprocess.TimeoutExpired:
            self.status.config(text="❌ Timeout")
            messagebox.showerror("Error", "Operation timed out (120 seconds)")
        except Exception as e:
            self.status.config(text="❌ Error")
            messagebox.showerror("Error", str(e))
        finally:
            # Re-enable buttons and clear password
            self.encrypt_btn.config(state=tk.NORMAL)
            self.decrypt_btn.config(state=tk.NORMAL)
            self.password.set("")
    
    def _validate_inputs(self):
        if not self.input_path.get():
            messagebox.showwarning("Warning", "Please select an input file")
            return False
        if not self.output_path.get():
            messagebox.showwarning("Warning", "Please select an output file")
            return False
        if not self.password.get():
            messagebox.showwarning("Warning", "Please enter a password")
            return False
        if not os.path.exists(self.input_path.get()):
            messagebox.showwarning("Warning", "Input file does not exist")
            return False
        return True

def main():
    root = tk.Tk()
    app = FileEncryptor(root)
    root.mainloop()

if __name__ == "__main__":
    main()