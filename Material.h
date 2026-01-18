#ifndef MATERIAL_H
#define MATERIAL_H

enum MaterialType{
    MAT_CONCRETE,
    MAT_METAL,
    MAT_GLASS,
    MAT_ROTUNDA_GLASS,
    MAT_DARK_ACCENT,
    MAT_ASPHALT,
    MAT_ROAD,
    MAT_MARKING,
    MAT_LAND,

    // --- NEW VISUAL HIERARCHY MATERIALS ---
    MAT_FLOOR_MATTE,      // √—÷Ì… €Ì— ·«„⁄… (··„‘Ì)
    MAT_METAL_STRUCTURAL, // „⁄œ‰ ⁄«·Ì «··„⁄«‰ (··ÂÌﬂ·)
    MAT_CORE_FEATURE      // „«œ… „„Ì“… (··„‰’… «·„—ﬂ“Ì…)
};

class Material{
public:
    static void apply(MaterialType type);
};

#endif