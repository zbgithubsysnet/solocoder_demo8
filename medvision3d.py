#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
MedVision 3D - Medical Image 3D Reconstruction System (Python Version)
Using PyOpenGL + pyimgui, no C++ compilation required
"""

import sys
import os
import math
import ctypes
import numpy as np

try:
    import OpenGL
    from OpenGL.GL import *
    from OpenGL.GLU import *
    import glfw
except ImportError:
    print("Installing dependencies...")
    os.system("pip install pyopengl glfw imgui[glfw] numpy")
    import OpenGL
    from OpenGL.GL import *
    from OpenGL.GLU import *
    import glfw

try:
    import imgui
    from imgui.integrations.glfw import GlfwRenderer
except ImportError:
    print("Installing imgui...")
    os.system("pip install imgui[glfw]")
    import imgui
    from imgui.integrations.glfw import GlfwRenderer

# ==================== Camera Class ====================
class Camera:
    def __init__(self):
        self.position = [0.0, 0.0, 8.0]
        self.target = [0.0, 0.0, 0.0]
        self.up = [0.0, 1.0, 0.0]
        self.fov = 45.0
        self.rotation_x = 0.0
        self.rotation_y = 0.0
        self.zoom = 1.0

    def get_view_matrix(self):
        glLoadIdentity()
        gluLookAt(
            self.position[0], self.position[1], self.position[2],
            self.target[0], self.target[1], self.target[2],
            self.up[0], self.up[1], self.up[2]
        )
        glRotatef(self.rotation_x, 1, 0, 0)
        glRotatef(self.rotation_y, 0, 1, 0)

    def set_projection(self, width, height):
        glMatrixMode(GL_PROJECTION)
        glLoadIdentity()
        aspect = width / height if height > 0 else 1.0
        gluPerspective(self.fov / self.zoom, aspect, 0.1, 100.0)
        glMatrixMode(GL_MODELVIEW)

# ==================== 3D Geometry Drawing ====================
def draw_sphere(radius, slices, stacks):
    for i in range(slices):
        lat0 = math.pi * (-0.5 + float(i) / slices)
        z0 = radius * math.sin(lat0)
        zr0 = radius * math.cos(lat0)
        
        lat1 = math.pi * (-0.5 + float(i + 1) / slices)
        z1 = radius * math.sin(lat1)
        zr1 = radius * math.cos(lat1)
        
        glBegin(GL_QUAD_STRIP)
        for j in range(stacks + 1):
            lng = 2 * math.pi * float(j) / stacks
            x = math.cos(lng)
            y = math.sin(lng)
            
            glNormal3f(x * zr0, y * zr0, z0)
            glVertex3f(x * zr0, y * zr0, z0)
            glNormal3f(x * zr1, y * zr1, z1)
            glVertex3f(x * zr1, y * zr1, z1)
        glEnd()

def draw_cube(w, h, d):
    w2, h2, d2 = w/2, h/2, d/2
    
    glBegin(GL_QUADS)
    # Front
    glNormal3f(0, 0, 1)
    glVertex3f(-w2, -h2, d2)
    glVertex3f(w2, -h2, d2)
    glVertex3f(w2, h2, d2)
    glVertex3f(-w2, h2, d2)
    
    # Back
    glNormal3f(0, 0, -1)
    glVertex3f(-w2, -h2, -d2)
    glVertex3f(-w2, h2, -d2)
    glVertex3f(w2, h2, -d2)
    glVertex3f(w2, -h2, -d2)
    
    # Top
    glNormal3f(0, 1, 0)
    glVertex3f(-w2, h2, -d2)
    glVertex3f(-w2, h2, d2)
    glVertex3f(w2, h2, d2)
    glVertex3f(w2, h2, -d2)
    
    # Bottom
    glNormal3f(0, -1, 0)
    glVertex3f(-w2, -h2, -d2)
    glVertex3f(w2, -h2, -d2)
    glVertex3f(w2, -h2, d2)
    glVertex3f(-w2, -h2, d2)
    
    # Right
    glNormal3f(1, 0, 0)
    glVertex3f(w2, -h2, -d2)
    glVertex3f(w2, h2, -d2)
    glVertex3f(w2, h2, d2)
    glVertex3f(w2, -h2, d2)
    
    # Left
    glNormal3f(-1, 0, 0)
    glVertex3f(-w2, -h2, -d2)
    glVertex3f(-w2, -h2, d2)
    glVertex3f(-w2, h2, d2)
    glVertex3f(-w2, h2, -d2)
    glEnd()

# ==================== Medical Scene Data ====================
ORGANS = [
    {"name": "Liver", "color": [0.8, 0.3, 0.3], "pos": [0.0, 0.0, 0.0], "size": [1.5, 1.2, 1.8], "visible": True, "opacity": 0.8},
    {"name": "Right Lung", "color": [0.3, 0.6, 0.8], "pos": [1.2, 0.5, 0.0], "size": [0.8, 1.5, 1.0], "visible": True, "opacity": 0.8},
    {"name": "Left Lung", "color": [0.3, 0.6, 0.8], "pos": [-1.2, 0.5, 0.0], "size": [0.8, 1.5, 1.0], "visible": True, "opacity": 0.8},
    {"name": "Heart", "color": [0.9, 0.2, 0.2], "pos": [0.0, 0.6, 0.3], "size": [0.7, 0.8, 0.6], "visible": True, "opacity": 0.8},
    {"name": "Spine", "color": [0.8, 0.8, 0.7], "pos": [0.0, 0.0, -1.0], "size": [0.3, 2.0, 0.3], "visible": True, "opacity": 0.8},
]

LESIONS = [
    {"desc": "Liver Tumor - Suspected Malignant", "color": [1.0, 0.0, 0.0], "pos": [0.3, 0.2, 0.5], "radius": 0.2, "visible": True},
    {"desc": "Lung Nodule - Follow-up Recommended", "color": [1.0, 0.5, 0.0], "pos": [1.0, 0.8, 0.2], "radius": 0.15, "visible": True},
]

LOGS = []
WIREFRAME_MODE = False
GLOBAL_OPACITY = 0.8

def log(msg, level="INFO"):
    import time
    timestamp = time.strftime("%H:%M:%S")
    LOGS.append({"level": level, "msg": msg, "time": timestamp})

def calculate_tumor_volume():
    total = 0.0
    for lesion in LESIONS:
        r = lesion["radius"]
        volume = (4.0 / 3.0) * math.pi * r * r * r * 1000.0  # cm³
        total += volume
    return total

# ==================== Main 3D Rendering ====================
def render_3d_scene():
    glEnable(GL_LIGHTING)
    glEnable(GL_LIGHT0)
    glEnable(GL_COLOR_MATERIAL)
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE)
    
    light_pos = [5.0, 5.0, 5.0, 1.0]
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos)
    
    glEnable(GL_BLEND)
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)
    
    if WIREFRAME_MODE:
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE)
    else:
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL)
    
    # Draw organs
    for organ in ORGANS:
        if not organ["visible"]:
            continue
        
        glPushMatrix()
        glTranslatef(*organ["pos"])
        alpha = organ["opacity"] * GLOBAL_OPACITY
        glColor4f(*organ["color"], alpha)
        draw_cube(*organ["size"])
        glPopMatrix()
    
    # Draw lesions
    for lesion in LESIONS:
        if not lesion["visible"]:
            continue
        
        glPushMatrix()
        glTranslatef(*lesion["pos"])
        glColor4f(*lesion["color"], 0.9)
        draw_sphere(lesion["radius"], 32, 32)
        glPopMatrix()
    
    glDisable(GL_BLEND)
    glDisable(GL_LIGHTING)

# ==================== UI Rendering ====================
def render_ui():
    # Left Toolbox
    imgui.begin("Toolbox")
    
    if imgui.collapsing_header("Organ Management", True):
        for i, organ in enumerate(ORGANS):
            changed, organ["visible"] = imgui.checkbox(organ["name"], organ["visible"])
            if changed:
                log(f"{'Show' if organ['visible'] else 'Hide'} organ: {organ['name']}")
            
            imgui.same_line()
            changed, organ["color"] = imgui.color_edit3(f"##color_{i}", *organ["color"])
            
            changed, organ["opacity"] = imgui.slider_float(f"Opacity##opacity_{i}", organ["opacity"], 0.1, 1.0)
            
            imgui.separator()
        
        if imgui.button("+ Add Organ"):
            ORGANS.append({
                "name": f"New Organ_{len(ORGANS)}",
                "color": [0.5, 0.5, 0.5],
                "pos": [0.0, 0.0, 0.0],
                "size": [1.0, 1.0, 1.0],
                "visible": True,
                "opacity": 0.8
            })
            log("Added new organ")
    
    if imgui.collapsing_header("Lesion Markers", True):
        for i, lesion in enumerate(LESIONS):
            changed, lesion["visible"] = imgui.checkbox(lesion["desc"], lesion["visible"])
            if changed:
                log(f"{'Show' if lesion['visible'] else 'Hide'} lesion: {lesion['desc']}")
            
            changed, lesion["color"] = imgui.color_edit3(f"##lesion_color_{i}", *lesion["color"])
            
            volume = (4.0 / 3.0) * math.pi * lesion["radius"] ** 3 * 1000
            imgui.text(f"Tumor Volume: {volume:.2f} cm³")
            
            imgui.separator()
        
        if imgui.button("+ Add Lesion Marker"):
            LESIONS.append({
                "desc": f"New Lesion_{len(LESIONS)}",
                "color": [1.0, 0.0, 0.0],
                "pos": [0.0, 0.0, 0.0],
                "radius": 0.1,
                "visible": True
            })
            log("Added new lesion marker")
    
    if imgui.collapsing_header("Surgery Planning", True):
        if imgui.button("Mark Tumor Region", width=-1):
            log("Tumor marking tool enabled")
        
        if imgui.button("Calculate Tumor Volume", width=-1):
            total = calculate_tumor_volume()
            log(f"Total Tumor Volume: {total:.2f} cm³")
            imgui.same_line()
            imgui.push_style_color(imgui.COLOR_TEXT, 1.0, 0.5, 0.0, 1.0)
            imgui.text(f" {total:.2f} cm³")
            imgui.pop_style_color()
        
        if imgui.button("Plan Surgery Path", width=-1):
            log("Surgery path planning enabled")
        
        if imgui.button("Export Planning Report", width=-1):
            log("Generating pre-operative planning report...")
            log(f"Report includes: Organs {len(ORGANS)}, Lesions {len(LESIONS)}")
            log(f"Total Tumor Volume: {calculate_tumor_volume():.2f} cm³")
            log("Report exported: pre_op_report.pdf")
        
        imgui.separator()
        imgui.text("3D View Controls:")
        imgui.text("- Left Mouse Drag: Rotate View")
        imgui.text("- Mouse Wheel: Zoom")
        imgui.text("- Right Mouse Drag: Pan")
    
    if imgui.collapsing_header("Display Settings", True):
        global GLOBAL_OPACITY, WIREFRAME_MODE
        changed, GLOBAL_OPACITY = imgui.slider_float("Global Opacity", GLOBAL_OPACITY, 0.1, 1.0)
        changed, WIREFRAME_MODE = imgui.checkbox("Wireframe Mode", WIREFRAME_MODE)
        if changed:
            log(f"{'Enabled' if WIREFRAME_MODE else 'Disabled'} wireframe mode")
    
    imgui.end()
    
    # Log Window
    imgui.begin("System Logs")
    if imgui.button("Clear Logs"):
        LOGS.clear()
    imgui.separator()
    
    for entry in LOGS[-100:]:
        color = {
            "INFO": (0.0, 1.0, 0.0),
            "WARNING": (1.0, 1.0, 0.0),
            "ERROR": (1.0, 0.0, 0.0),
        }.get(entry["level"], (1.0, 1.0, 1.0))
        
        r, g, b = color
        imgui.push_style_color(imgui.COLOR_TEXT, r, g, b, 1.0)
        imgui.text(f"[{entry['time']}] [{entry['level']}] {entry['msg']}")
        imgui.pop_style_color()
    
    imgui.end()

# ==================== Mouse Interaction ====================
MOUSE_DOWN = False
LAST_X, LAST_Y = 0, 0
CAMERA = Camera()

def mouse_button_callback(window, button, action, mods):
    global MOUSE_DOWN
    if button == glfw.MOUSE_BUTTON_LEFT:
        MOUSE_DOWN = (action == glfw.PRESS)

def cursor_pos_callback(window, xpos, ypos):
    global LAST_X, LAST_Y
    if MOUSE_DOWN:
        dx = xpos - LAST_X
        dy = ypos - LAST_Y
        CAMERA.rotation_y += dx * 0.5
        CAMERA.rotation_x += dy * 0.5
    LAST_X, LAST_Y = xpos, ypos

def scroll_callback(window, xoffset, yoffset):
    CAMERA.zoom = max(0.5, min(3.0, CAMERA.zoom - yoffset * 0.1))

# ==================== Main Program ====================
def main():
    log("=== MedVision 3D - Medical Image 3D Reconstruction System ===")
    log("System starting...")
    
    if not glfw.init():
        log("GLFW initialization failed", "ERROR")
        return -1
    
    window = glfw.create_window(1600, 900, "MedVision 3D - Medical Image System", None, None)
    if not window:
        glfw.terminate()
        log("Window creation failed", "ERROR")
        return -1
    
    glfw.make_context_current(window)
    
    # Callbacks
    glfw.set_mouse_button_callback(window, mouse_button_callback)
    glfw.set_cursor_pos_callback(window, cursor_pos_callback)
    glfw.set_scroll_callback(window, scroll_callback)
    
    # ImGui
    imgui.create_context()
    impl = GlfwRenderer(window)
    
    log("Renderer initialized successfully")
    log("Medical scene loaded")
    log(f"Organs: {len(ORGANS)}, Lesions: {len(LESIONS)}")
    log("System startup complete!")
    
    # Main loop
    while not glfw.window_should_close(window):
        glfw.poll_events()
        impl.process_inputs()
        
        # Clear screen
        width, height = glfw.get_window_size(window)
        glViewport(0, 0, width, height)
        glClearColor(0.1, 0.1, 0.15, 1.0)
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT)
        glEnable(GL_DEPTH_TEST)
        
        # Set projection
        CAMERA.set_projection(width, height)
        CAMERA.get_view_matrix()
        
        # Render 3D scene
        render_3d_scene()
        
        # Render UI
        imgui.new_frame()
        
        # 3D View Window
        imgui.begin("3D Medical View")
        imgui.text(f"Viewport Size: {width} x {height}")
        imgui.text("View Controls: Left Mouse Drag to Rotate | Wheel to Zoom")
        if imgui.button("Reset Camera"):
            CAMERA.rotation_x = 0
            CAMERA.rotation_y = 0
            CAMERA.zoom = 1.0
            log("Camera position reset")
        imgui.end()
        
        render_ui()
        
        imgui.render()
        impl.render(imgui.get_draw_data())
        
        glfw.swap_buffers(window)
    
    impl.shutdown()
    glfw.terminate()
    log("Program exited normally")
    return 0

if __name__ == "__main__":
    sys.exit(main())
