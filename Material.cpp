#include "Material.h"
#include <GL/freeglut.h>
void Material::apply(MaterialType type) {
    float ambient[4];
    float diffuse[4];
    float specular[4];
    float shininess=0.0f;
    bool forceColor=false;

    switch(type){
        // --- Infrastructure ---
    case MAT_CONCRETE:
        ambient[0]=0.30f; ambient[1]=0.30f; ambient[2]=0.30f; ambient[3]=1.0f;
        diffuse[0]=0.55f; diffuse[1]=0.55f; diffuse[2]=0.57f; diffuse[3]=1.0f;
        specular[0]=0.10f; specular[1]=0.10f; specular[2]=0.10f; specular[3]=1.0f;
        shininess=10.0f;
        forceColor=true;
        break;

    case MAT_ASPHALT:
        ambient[0]=0.12f; ambient[1]=0.12f; ambient[2]=0.12f; ambient[3]=1.0f;
        diffuse[0]=0.18f; diffuse[1]=0.18f; diffuse[2]=0.18f; diffuse[3]=1.0f;
        specular[0]=0.0f; specular[1]=0.0f; specular[2]=0.0f; specular[3]=1.0f;
        shininess=0.0f;
        forceColor=true;
        break;

    case MAT_ROAD:
        ambient[0]=0.20f; ambient[1]=0.20f; ambient[2]=0.20f; ambient[3]=1.0f;
        diffuse[0]=0.28f; diffuse[1]=0.28f; diffuse[2]=0.28f; diffuse[3]=1.0f;
        specular[0]=0.10f; specular[1]=0.10f; specular[2]=0.10f; specular[3]=1.0f;
        shininess=15.0f;
        forceColor=true;
        break;

    case MAT_DARK_ACCENT:
        ambient[0]=0.10f; ambient[1]=0.10f; ambient[2]=0.10f; ambient[3]=1.0f;
        diffuse[0]=0.15f; diffuse[1]=0.15f; diffuse[2]=0.15f; diffuse[3]=1.0f;
        specular[0]=0.05f; specular[1]=0.05f; specular[2]=0.05f; specular[3]=1.0f;
        shininess=5.0f;
        forceColor=true;
        break;

    case MAT_MARKING:
        ambient[0]=0.80f; ambient[1]=0.80f; ambient[2]=0.80f; ambient[3]=1.0f;
        diffuse[0]=0.90f; diffuse[1]=0.90f; diffuse[2]=0.90f; diffuse[3]=1.0f;
        specular[0]=0.0f; specular[1]=0.0f; specular[2]=0.0f; specular[3]=1.0f;
        shininess=0.0f;
        forceColor=true;
        break;

    case MAT_LAND:
        ambient[0]=0.15f; ambient[1]=0.18f; ambient[2]=0.15f; ambient[3]=1.0f;
        diffuse[0]=0.22f; diffuse[1]=0.25f; diffuse[2]=0.22f; diffuse[3]=1.0f;
        specular[0]=0.0f; specular[1]=0.0f; specular[2]=0.0f; specular[3]=1.0f;
        shininess=0.0f;
        forceColor=true;
        break;

        // --- Architectural Materials ---
    case MAT_METAL:
        ambient[0]=0.25f; ambient[1]=0.25f; ambient[2]=0.28f; ambient[3]=1.0f;
        diffuse[0]=0.40f; diffuse[1]=0.40f; diffuse[2]=0.45f; diffuse[3]=1.0f;
        specular[0]=0.60f; specular[1]=0.60f; specular[2]=0.65f; specular[3]=1.0f;
        shininess=32.0f;
        forceColor=false;
        break;

    case MAT_GLASS:
        ambient[0]=0.10f; ambient[1]=0.15f; ambient[2]=0.18f; ambient[3]=0.4f;
        diffuse[0]=0.10f; diffuse[1]=0.15f; diffuse[2]=0.20f; diffuse[3]=0.4f;
        specular[0]=0.80f; specular[1]=0.80f; specular[2]=0.85f; specular[3]=1.0f;
        shininess=60.0f;
        forceColor=false;
        break;

        // --- UPDATED ROTUNDA MATERIALS (Hierarchy) ---

        // 1. زجاج الروتوندا (أكثر شفافية ولمعاناً)
    case MAT_ROTUNDA_GLASS:
        ambient[0]=0.05f; ambient[1]=0.05f; ambient[2]=0.1f; ambient[3]=0.2f; // Alpha 0.2
        diffuse[0]=0.1f; diffuse[1]=0.1f; diffuse[2]=0.2f; diffuse[3]=0.2f;
        specular[0]=0.9f; specular[1]=0.9f; specular[2]=1.0f; specular[3]=1.0f; // لمعان عالي
        shininess=100.0f; // بقعة ضوء مركزة وصغيرة
        forceColor=false;
        break;

        // 2. أرضية غير لامعة (للمشي - تمنع التشتت)
    case MAT_FLOOR_MATTE:
        ambient[0]=0.4f; ambient[1]=0.4f; ambient[2]=0.42f; ambient[3]=1.0f;
        diffuse[0]=0.6f; diffuse[1]=0.6f; diffuse[2]=0.65f; diffuse[3]=1.0f;
        specular[0]=0.0f; specular[1]=0.0f; specular[2]=0.0f; specular[3]=1.0f; // لا يوجد انعكاس
        shininess=0.0f;
        forceColor=true; // رمادي فاتح مريح
        break;

        // 3. معدن هيكلي (للزعانف والأعمدة - لمعان قوي لإظهار الشكل)
    case MAT_METAL_STRUCTURAL:
        ambient[0]=0.2f; ambient[1]=0.2f; ambient[2]=0.25f; ambient[3]=1.0f;
        diffuse[0]=0.3f; diffuse[1]=0.3f; diffuse[2]=0.35f; diffuse[3]=1.0f;
        specular[0]=0.8f; specular[1]=0.8f; specular[2]=0.9f; specular[3]=1.0f; // انعكاس قوي
        shininess=80.0f; // لمعة معدنية مصقولة
        forceColor=false; // يأخذ لون العنصر (غالباً رمادي مزرق)
        break;

        // 4. العنصر المميز (للمنصة المركزية - داكن ولامع "Piano Black")
    case MAT_CORE_FEATURE:
        ambient[0]=0.05f; ambient[1]=0.05f; ambient[2]=0.05f; ambient[3]=1.0f;
        diffuse[0]=0.1f; diffuse[1]=0.1f; diffuse[2]=0.1f; diffuse[3]=1.0f;
        specular[0]=0.7f; specular[1]=0.7f; specular[2]=0.7f; specular[3]=1.0f; // لمعان متوسط
        shininess=60.0f;
        forceColor=true; // أسود
        break;

    }

    // تطبيق الخصائص على OpenGL
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,ambient);
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diffuse);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,specular);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,shininess);

    if(forceColor){
        glColor4fv(diffuse);
    }
}