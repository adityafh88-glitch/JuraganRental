# Model prop Arena Esports (low-poly, warna polos, gaya sama dengan JR_RentalProps.blend).
# Satuan meter, titik asal di dasar tengah, bagian DEPAN menghadap -Y (konvensi AddProp: FaceYaw 0 = menghadap +X actor).
# Jalankan di Blender (MCP atau: blender --background --python Tools/blender_arena_props.py -- export).
# Hasil: ArtSource/Props/JR_ArenaProps.blend dan ArtSource/Props/SM_<nama>.fbx
import math
import os
import sys

import bpy

ROOT = r"D:\Dev\JuraganRental"
PROPS = os.path.join(ROOT, "ArtSource", "Props")

# ---------------- material ----------------
_mats = {}


def M(name, rgb, rough=0.5, emit=0.0):
    if name in _mats:
        return _mats[name]
    m = bpy.data.materials.get(name) or bpy.data.materials.new(name)
    m.use_nodes = True
    b = m.node_tree.nodes.get("Principled BSDF")
    b.inputs["Base Color"].default_value = (*rgb, 1.0)
    b.inputs["Roughness"].default_value = rough
    if emit > 0:
        b.inputs["Emission Color"].default_value = (*rgb, 1.0)
        b.inputs["Emission Strength"].default_value = emit
    m.diffuse_color = (*rgb, 1.0)
    _mats[name] = m
    return m


def srgb(h):
    """Hex sRGB -> linear (Blender bekerja di ruang linear)."""
    c = [((h >> s) & 255) / 255.0 for s in (16, 8, 0)]
    return tuple(x / 12.92 if x <= 0.04045 else ((x + 0.055) / 1.055) ** 2.4 for x in c)


# ---------------- bentuk dasar ----------------
_parts = []


def _finish(o, mat, bevel):
    o.data.materials.append(mat)
    if bevel > 0:
        md = o.modifiers.new("Bevel", "BEVEL")
        md.width = bevel
        md.segments = 2
        md.limit_method = "ANGLE"
    _parts.append(o)
    return o


def box(size, loc, mat, bevel=0.0, rot=(0, 0, 0)):
    bpy.ops.mesh.primitive_cube_add(size=1, location=loc, rotation=[math.radians(a) for a in rot])
    o = bpy.context.active_object
    o.scale = size
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    return _finish(o, mat, bevel)


def cyl(r, depth, loc, mat, verts=16, rot=(0, 0, 0), r2=None, bevel=0.0):
    if r2 is None:
        bpy.ops.mesh.primitive_cylinder_add(vertices=verts, radius=r, depth=depth, location=loc, rotation=[math.radians(a) for a in rot])
    else:
        bpy.ops.mesh.primitive_cone_add(vertices=verts, radius1=r, radius2=r2, depth=depth, location=loc, rotation=[math.radians(a) for a in rot])
    return _finish(bpy.context.active_object, mat, bevel)


def sph(r, loc, mat, seg=12, scale=(1, 1, 1)):
    bpy.ops.mesh.primitive_uv_sphere_add(segments=seg, ring_count=max(6, seg // 2), radius=r, location=loc)
    o = bpy.context.active_object
    o.scale = scale
    bpy.ops.object.transform_apply(location=False, rotation=False, scale=True)
    return _finish(o, mat, 0)


def torus(R, r, loc, mat, rot=(0, 0, 0), maj=20, mnr=6):
    bpy.ops.mesh.primitive_torus_add(major_radius=R, minor_radius=r, major_segments=maj, minor_segments=mnr, location=loc, rotation=[math.radians(a) for a in rot])
    return _finish(bpy.context.active_object, mat, 0)


def build(name, slot):
    """Gabungkan bagian yang dibuat sejak build terakhir menjadi satu objek bernama name."""
    global _parts
    parts = [p for p in _parts if p.name in bpy.data.objects]
    _parts = []
    bpy.ops.object.select_all(action="DESELECT")
    for p in parts:
        p.select_set(True)
    bpy.context.view_layer.objects.active = parts[0]
    for p in parts:
        bpy.context.view_layer.objects.active = p
        for md in list(p.modifiers):
            bpy.ops.object.modifier_apply(modifier=md.name)
    bpy.context.view_layer.objects.active = parts[0]
    bpy.ops.object.join()
    o = bpy.context.active_object
    o.name = name
    o.data.name = name
    bpy.ops.object.shade_flat()
    # titik asal di dasar tengah
    bpy.context.scene.cursor.location = (0, 0, 0)
    bpy.ops.object.origin_set(type="ORIGIN_CURSOR")
    o.location = (slot[0], slot[1], 0)
    return o


# ---------------- palet ----------------
def palette():
    return dict(
        hitam=M("M_Hitam_Gloss", srgb(0x16171b), 0.25),
        hitam_m=M("M_Hitam_Doff", srgb(0x24262c), 0.7),
        logam=M("M_Logam", srgb(0x5a5f66), 0.35),
        logam_g=M("M_Logam_Gelap", srgb(0x2b2e33), 0.4),
        biru=M("M_LED_Biru", srgb(0x2f7dff), 0.3, 3.0),
        cyan=M("M_LED_Cyan", srgb(0x29d3ff), 0.3, 3.0),
        pink=M("M_LED_Pink", srgb(0xff3cc8), 0.3, 3.0),
        layar=M("M_TV_Screen", srgb(0x0d0f12), 0.15),
        kaca=M("M_Kaca_Gelap", srgb(0x1c2a36), 0.1),
        merah=M("M_Kursi_Merah", srgb(0xc8202c), 0.55),
        merah_t=M("M_Kursi_Merah_Tua", srgb(0x7e141c), 0.6),
        jahit=M("M_Jahitan_Putih", srgb(0xe8e6df), 0.6),
        emas=M("M_Emas", srgb(0xf2b93a), 0.25),
        emas_t=M("M_Emas_Tua", srgb(0xb07a1c), 0.3),
        kayu=M("M_Kayu", srgb(0x7a4a22), 0.7),
        kayu_t=M("M_Kayu_Tua", srgb(0x4a2c16), 0.7),
        putih=M("M_Putih", srgb(0xe9e7e1), 0.5),
        lensa=M("M_Lensa", srgb(0xfff2b0), 0.1, 4.0),
        kuning=M("M_Stiker_Kuning", srgb(0xffd23a), 0.5),
    )


# ---------------- model ----------------
def ps4(P, slot):
    # Konsol generasi baru: dua lapis pipih miring dengan celah gelap dan lampu biru di atas
    box((0.275, 0.305, 0.022), (0, 0, 0.013), P["hitam_m"], 0.004)
    box((0.27, 0.29, 0.004), (0, 0.004, 0.026), P["hitam"], 0)
    box((0.275, 0.28, 0.022), (0, 0.012, 0.039), P["hitam"], 0.004)	# lapis atas sedikit mundur (siluet miring)
    box((0.006, 0.26, 0.002), (0.02, 0.012, 0.0505), P["biru"], 0)		# lampu biru
    box((0.04, 0.004, 0.006), (-0.08, -0.141, 0.026), P["biru"], 0)		# lampu depan
    for x in (-0.11, 0.11):
        for y in (-0.12, 0.12):
            box((0.02, 0.02, 0.003), (x, y, 0.0015), P["logam_g"], 0)
    return build("SM_PS4", slot)


def tv_datar(P, slot):
    W, H = 0.98, 0.56
    z = 0.09 + H / 2
    box((W, 0.045, H), (0, 0.01, z), P["hitam"], 0.006)							# bingkai tipis
    box((W - 0.03, 0.006, H - 0.03), (0, -0.0135, z), P["layar"], 0)				# layar (diganti saat runtime)
    box((W * 0.6, 0.06, H * 0.6), (0, 0.045, z), P["hitam_m"], 0.01)				# punggung
    box((0.08, 0.012, 0.012), (0, -0.016, 0.09 - 0.004), P["logam"], 0)			# logo bawah
    for x in (-0.36, 0.36):
        box((0.03, 0.2, 0.012), (x, 0.0, 0.006), P["logam_g"], 0.003)			# kaki
        box((0.03, 0.03, 0.09), (x, 0.0, 0.045), P["logam_g"], 0.003)
    box((0.01, 0.004, 0.006), (0.4, -0.016, 0.083), P["biru"], 0)				# lampu siaga
    return build("SM_TV_Datar", slot)


def pc_gaming(P, slot):
    W, D, H = 0.22, 0.46, 0.48
    box((W, D, 0.03), (0, 0, 0.015), P["hitam_m"], 0.005)							# alas
    box((W, D, 0.025), (0, 0, H - 0.0125), P["hitam_m"], 0.005)					# atap
    box((0.012, D, H - 0.05), (-W / 2 + 0.006, 0, H / 2), P["hitam"], 0.003)		# sisi kiri
    box((0.006, D - 0.02, H - 0.06), (W / 2 - 0.003, 0, H / 2), P["kaca"], 0)		# kaca samping
    box((W, 0.02, H - 0.05), (0, -D / 2 + 0.01, H / 2), P["hitam"], 0.004)			# panel depan
    for i, z in enumerate((0.11, 0.24, 0.37)):
        torus(0.065, 0.008, (0, -D / 2 - 0.002, z), P["pink"] if i % 2 == 0 else P["cyan"], rot=(90, 0, 0))
        cyl(0.03, 0.006, (0, -D / 2 - 0.001, z), P["hitam_m"], rot=(90, 0, 0))
    # isi terlihat dari kaca: papan, kartu grafis berlampu
    box((0.01, D - 0.08, H - 0.12), (-0.05, 0.02, H / 2), P["logam_g"], 0)
    box((0.12, 0.28, 0.04), (0.03, 0.03, 0.2), P["hitam"], 0.004)
    box((0.002, 0.26, 0.006), (0.091, 0.03, 0.2), P["cyan"], 0)
    box((0.004, D - 0.03, 0.006), (W / 2 - 0.005, 0, H - 0.04), P["pink"], 0)		# lis RGB atas
    box((0.03, 0.006, 0.006), (0.06, -D / 2 - 0.002, H - 0.04), P["putih"], 0)		# tombol
    return build("SM_PC_Gaming", slot)


def monitor_gaming(P, slot):
    W, H = 0.64, 0.37
    z = 0.13 + H / 2
    box((W, 0.03, H), (0, 0.0, z), P["hitam"], 0.004)
    box((W - 0.02, 0.004, H - 0.02), (0, -0.0155, z), P["layar"], 0)
    box((0.16, 0.05, 0.12), (0, 0.035, z), P["hitam_m"], 0.008)
    box((0.04, 0.03, 0.2), (0, 0.06, 0.12), P["hitam_m"], 0.005)					# leher
    # kaki V berlis merah
    for a in (-30, 30):
        box((0.035, 0.24, 0.015), (0.0, -0.03, 0.0075), P["hitam_m"], 0.003, rot=(0, 0, a))
    box((0.006, 0.18, 0.004), (0.0, -0.06, 0.016), P["merah"], 0)
    box((W - 0.04, 0.004, 0.004), (0, -0.017, 0.13 - 0.004), P["merah"], 0)		# lis bawah layar
    return build("SM_Monitor_Gaming", slot)


def kursi_gaming(P, slot):
    # Kursi racing: dudukan berbantalan samping, sandaran tinggi bersayap, bantal kepala & pinggang, kaki bintang 5
    seatZ = 0.48
    box((0.5, 0.5, 0.09), (0, 0.0, seatZ), P["hitam_m"], 0.02)
    box((0.3, 0.46, 0.02), (0, -0.01, seatZ + 0.05), P["merah"], 0.008)			# panel tengah merah
    for x in (-0.22, 0.22):
        box((0.09, 0.48, 0.07), (x, 0.0, seatZ + 0.07), P["hitam_m"], 0.02, rot=(0, 15 if x < 0 else -15, 0))
    # sandaran (miring 10 derajat)
    back = box((0.5, 0.1, 0.82), (0, 0.27, seatZ + 0.47), P["hitam_m"], 0.025, rot=(-10, 0, 0))
    box((0.26, 0.02, 0.7), (0, 0.215, seatZ + 0.44), P["merah"], 0.006, rot=(-10, 0, 0))
    for x in (-0.2, 0.2):
        box((0.1, 0.12, 0.62), (x, 0.24, seatZ + 0.4), P["hitam_m"], 0.02, rot=(-10, 0, 0))		# bantalan samping
        box((0.012, 0.01, 0.55), (x * 0.68, 0.2, seatZ + 0.42), P["jahit"], 0, rot=(-10, 0, 0))	# jahitan
    for x in (-0.19, 0.19):
        box((0.12, 0.1, 0.16), (x, 0.34, seatZ + 0.78), P["merah_t"], 0.02, rot=(-10, 0, 0))		# sayap bahu
    box((0.22, 0.08, 0.12), (0, 0.32, seatZ + 0.82), P["hitam"], 0.03, rot=(-10, 0, 0))			# bantal kepala
    box((0.07, 0.004, 0.03), (0, 0.278, seatZ + 0.83), P["merah"], 0, rot=(-10, 0, 0))
    box((0.26, 0.08, 0.1), (0, 0.2, seatZ + 0.17), P["hitam"], 0.03)								# bantal pinggang
    for x in (-0.3, 0.3):																			# sandaran tangan
        box((0.06, 0.26, 0.03), (x, 0.0, seatZ + 0.22), P["hitam_m"], 0.008)
        box((0.04, 0.04, 0.22), (x, 0.06, seatZ + 0.1), P["logam_g"], 0.004)
    box((0.3, 0.3, 0.04), (0, 0.02, seatZ - 0.06), P["logam_g"], 0.005)							# mekanisme
    cyl(0.03, 0.26, (0, 0.02, seatZ - 0.2), P["logam"], 12)										# tabung gas
    cyl(0.045, 0.1, (0, 0.02, 0.17), P["hitam_m"], 12)
    for i in range(5):																				# kaki bintang + roda
        a = math.radians(90 + i * 72)
        cx, cy = 0.17 * math.cos(a), 0.02 + 0.17 * math.sin(a)
        box((0.33, 0.05, 0.035), (cx, cy, 0.09), P["hitam_m"], 0.008, rot=(0, 0, math.degrees(a)))
        ex, ey = 0.33 * math.cos(a), 0.02 + 0.33 * math.sin(a)
        cyl(0.032, 0.03, (ex, ey, 0.032), P["hitam"], 10, rot=(90, 0, math.degrees(a)))
    return build("SM_Kursi_Gaming", slot)


def meja_gaming(P, slot):
    W, D, H = 1.3, 0.65, 0.75
    box((W, D, 0.03), (0, 0, H - 0.015), P["hitam"], 0.006)
    box((W - 0.02, 0.006, 0.01), (0, -D / 2 - 0.002, H - 0.016), P["cyan"], 0)		# lis LED depan
    box((W * 0.9, D * 0.85, 0.003), (0, 0, H + 0.0015), P["hitam_m"], 0)			# alas mouse besar
    for x in (-W / 2 + 0.08, W / 2 - 0.08):											# kaki bentuk Z
        box((0.06, D - 0.05, 0.04), (x, 0, 0.02), P["logam_g"], 0.006)
        box((0.06, 0.06, H - 0.07), (x, 0.0, H / 2), P["logam_g"], 0.006, rot=(-12, 0, 0))
        box((0.06, D - 0.1, 0.04), (x, 0, H - 0.05), P["logam_g"], 0.006)
        box((0.008, 0.004, 0.3), (x, -0.034, H / 2), P["merah"], 0, rot=(-12, 0, 0))
    box((W - 0.2, 0.03, 0.06), (0, D / 2 - 0.05, H - 0.07), P["logam_g"], 0.005)		# palang belakang
    return build("SM_Meja_Gaming", slot)


def truss_panggung(P, slot):
    # Rangka truss persegi: dua menara + balok atas (bentang 5,4 m, tinggi 3 m)
    Wt, Ht, s = 5.4, 3.0, 0.3
    def tower(cx):
        for dx in (-s / 2, s / 2):
            for dy in (-s / 2, s / 2):
                cyl(0.022, Ht, (cx + dx, dy, Ht / 2), P["logam"], 8)
        n = 10
        for i in range(n):
            z0 = i * Ht / n
            L = math.hypot(s, Ht / n)
            ang = math.degrees(math.atan2(s, Ht / n))
            for dy in (-s / 2, s / 2):
                cyl(0.01, L, (cx, dy, z0 + Ht / n / 2), P["logam"], 6, rot=(0, ang if i % 2 else -ang, 0))
        box((s + 0.12, s + 0.12, 0.02), (cx, 0, 0.01), P["logam_g"], 0.004)
    tower(-Wt / 2 + s / 2)
    tower(Wt / 2 - s / 2)
    for dy in (-s / 2, s / 2):
        for dz in (Ht - s, Ht):
            cyl(0.022, Wt, (0, dy, dz), P["logam"], 8, rot=(0, 90, 0))
    n = 18
    for i in range(n):
        x0 = -Wt / 2 + i * Wt / n
        L = math.hypot(s, Wt / n)
        ang = math.degrees(math.atan2(s, Wt / n))
        for dy in (-s / 2, s / 2):
            cyl(0.01, L, (x0 + Wt / n / 2, dy, Ht - s / 2), P["logam"], 6, rot=(0, 90 + (ang if i % 2 else -ang), 0))
    return build("SM_Truss_Panggung", slot)


def speaker(P, slot):
    W, D, H = 0.46, 0.42, 0.72
    box((W, D, H), (0, 0, H / 2), P["hitam_m"], 0.015)
    box((W - 0.04, 0.01, H - 0.04), (0, -D / 2 - 0.002, H / 2), P["hitam"], 0)
    for z, r in ((0.22, 0.15), (0.5, 0.1)):
        torus(r, 0.012, (0, -D / 2 - 0.006, z), P["logam"], rot=(90, 0, 0), maj=24)
        cyl(r * 0.85, 0.01, (0, -D / 2 - 0.004, z), P["logam_g"], 20, rot=(90, 0, 0))
        cyl(r * 0.3, 0.012, (0, -D / 2 - 0.01, z), P["hitam"], 12, rot=(90, 0, 0))
    box((0.1, 0.01, 0.03), (0, -D / 2 - 0.006, 0.66), P["putih"], 0)
    box((0.04, 0.006, 0.012), (0.17, -D / 2 - 0.006, 0.66), P["biru"], 0)
    return build("SM_Speaker_Panggung", slot)


def lampu_sorot(P, slot):
    # Lampu moving-head: alas, lengan U, kepala silinder dengan lensa menghadap depan-atas
    box((0.36, 0.3, 0.12), (0, 0, 0.06), P["hitam_m"], 0.015)
    box((0.08, 0.004, 0.04), (0.08, -0.152, 0.07), P["biru"], 0)
    cyl(0.1, 0.04, (0, 0, 0.14), P["logam_g"], 16)
    for x in (-0.15, 0.15):
        box((0.04, 0.1, 0.26), (x, 0, 0.29), P["hitam_m"], 0.01)
    cyl(0.12, 0.28, (0, -0.02, 0.36), P["hitam"], 16, rot=(70, 0, 0), bevel=0.01)
    cyl(0.1, 0.02, (0, -0.15, 0.41), P["lensa"], 16, rot=(70, 0, 0))
    return build("SM_Lampu_Sorot", slot)


def kamera_siaran(P, slot):
    H = 1.35
    for i in range(3):																	# kaki tripod
        a = math.radians(90 + i * 120)
        L = 1.45
        tilt = 18
        cx, cy = 0.22 * math.cos(a), 0.22 * math.sin(a)
        o = cyl(0.016, L, (cx, cy, H / 2), P["logam_g"], 8, rot=(0, 0, 0))
        o.rotation_euler = (math.radians(tilt) * math.sin(a), -math.radians(tilt) * math.cos(a), 0)
        bpy.ops.object.select_all(action="DESELECT"); o.select_set(True); bpy.context.view_layer.objects.active = o
        bpy.ops.object.transform_apply(location=False, rotation=True, scale=False)
        box((0.05, 0.05, 0.02), (cx * 2.0, cy * 2.0, 0.01), P["hitam_m"], 0)
    cyl(0.05, 0.08, (0, 0, H + 0.04), P["hitam_m"], 12)									# kepala tripod
    box((0.2, 0.42, 0.22), (0, 0.04, H + 0.19), P["hitam_m"], 0.02)						# badan kamera
    box((0.205, 0.2, 0.06), (0, 0.06, H + 0.27), P["putih"], 0.01)						# panel samping
    cyl(0.07, 0.24, (0, -0.28, H + 0.18), P["hitam"], 16, rot=(90, 0, 0), bevel=0.006)	# lensa
    cyl(0.074, 0.04, (0, -0.36, H + 0.18), P["logam_g"], 16, rot=(90, 0, 0))
    cyl(0.06, 0.004, (0, -0.402, H + 0.18), P["kaca"], 16, rot=(90, 0, 0))
    box((0.14, 0.12, 0.09), (-0.16, 0.04, H + 0.33), P["hitam"], 0.01)					# layar bidik
    box((0.03, 0.005, 0.03), (0.05, -0.17, H + 0.32), P["merah"], 0)					# lampu tally
    box((0.02, 0.4, 0.02), (0.0, 0.32, H + 0.1), P["logam_g"], 0.004, rot=(20, 0, 0))	# gagang kendali
    return build("SM_Kamera_Siaran", slot)


def piala(P, slot):
    box((0.16, 0.16, 0.05), (0, 0, 0.025), P["kayu_t"], 0.006)
    box((0.12, 0.12, 0.05), (0, 0, 0.075), P["hitam"], 0.006)
    box((0.08, 0.004, 0.025), (0, -0.062, 0.075), P["emas"], 0)							# plakat
    cyl(0.03, 0.03, (0, 0, 0.115), P["emas_t"], 16)
    cyl(0.015, 0.09, (0, 0, 0.175), P["emas"], 12)
    sph(0.03, (0, 0, 0.22), P["emas"], 12)
    cyl(0.03, 0.14, (0, 0, 0.3), P["emas"], 20, r2=0.085)								# mangkuk piala (melebar ke atas)
    torus(0.085, 0.008, (0, 0, 0.37), P["emas_t"], maj=24)
    for x in (-0.1, 0.1):
        torus(0.04, 0.009, (x, 0, 0.3), P["emas"], rot=(90, 0, 0), maj=14)				# gagang
    sph(0.018, (0, 0, 0.395), P["emas"], 10)
    return build("SM_Piala", slot)


def lemari_pajang(P, slot):
    W, D, H = 1.6, 0.48, 2.0
    box((W, 0.03, H), (0, D / 2 - 0.015, H / 2), P["kayu_t"], 0)						# belakang
    for x in (-W / 2 + 0.03, W / 2 - 0.03):
        box((0.06, D, H), (x, 0, H / 2), P["kayu"], 0.006)							# sisi
    box((W, D, 0.12), (0, 0, 0.06), P["kayu"], 0.008)									# alas
    box((W, D + 0.04, 0.06), (0, -0.02, H - 0.03), P["kayu"], 0.008)					# atap
    for z in (0.6, 1.1, 1.6):
        box((W - 0.12, D - 0.06, 0.025), (0, 0.0, z), P["kayu_t"], 0.004)				# rak
        box((W - 0.14, 0.006, 0.012), (0, -D / 2 + 0.04, z + 0.019), P["emas"], 0)	# lis lampu rak
    box((W - 0.12, 0.02, 0.025), (0, -D / 2 + 0.02, H - 0.08), P["lensa"], 0)			# lampu atas
    box((0.5, 0.01, 0.08), (0, -D / 2 - 0.006, H - 0.03), P["hitam"], 0)				# papan nama kecil
    return build("SM_Lemari_Pajang", slot)


def kaset_emas(P, slot):
    box((0.13, 0.022, 0.18), (0, 0, 0.09), P["emas"], 0.004)
    box((0.1, 0.004, 0.08), (0, -0.012, 0.11), P["hitam"], 0)
    box((0.06, 0.005, 0.02), (0, -0.0125, 0.04), P["kuning"], 0)
    return build("SM_Kaset_Emas", slot)


MODELS = [ps4, tv_datar, pc_gaming, monitor_gaming, kursi_gaming, meja_gaming, truss_panggung,
          speaker, lampu_sorot, kamera_siaran, piala, lemari_pajang, kaset_emas]


def build_all():
    for o in list(bpy.data.objects):
        bpy.data.objects.remove(o, do_unlink=True)
    _mats.clear()
    P = palette()
    out = []
    x = 0.0
    for f in MODELS:
        o = f(P, (x, 0))
        out.append(o)
        x += max(1.2, o.dimensions.x + 0.6)
    return out


def export_all(objs):
    for o in objs:
        keep = o.location.copy()
        o.location = (0, 0, 0)
        bpy.ops.object.select_all(action="DESELECT")
        o.select_set(True)
        bpy.context.view_layer.objects.active = o
        bpy.ops.export_scene.fbx(filepath=os.path.join(PROPS, o.name + ".fbx"), use_selection=True, object_types={"MESH"},
                                 apply_scale_options="FBX_SCALE_ALL", use_mesh_modifiers=True, mesh_smooth_type="FACE",
                                 add_leaf_bones=False, bake_anim=False)
        o.location = keep
    bpy.ops.wm.save_as_mainfile(filepath=os.path.join(PROPS, "JR_ArenaProps.blend"), copy=True)


if __name__ == "__main__":
    objs = build_all()
    if "export" in sys.argv:
        export_all(objs)
