# سير عمل GitHub لوحدة الشخص الثاني

## الفرع

أنشئ فرعاً من آخر نسخة مدمجة من المشروع:

`feature/person2-restaurant-plaza`

## تقسيم commits المقترح

1. `feat(person2): add restaurant building and exterior sign`
2. `feat(person2): add restaurant interior and plaza props`
3. `feat(person2): add glass rendering and restaurant point lights`
4. `feat(person2): animate restaurant door and ceiling fan`
5. `feat(person2): add background music and door audio`
6. `build(person2): integrate restaurant module in Visual Studio project`
7. `docs(person2): add integration guide and acceptance tests`

من الأفضل أن تكون commits صغيرة وواضحة كي يسهل مراجعة أي تعارض أو التراجع عن جزء محدد.

## الملفات التي تخص الشخص الثاني

- `RestaurantScene.h/.cpp`
- `RestaurantAudio.h/.cpp`
- `assets/audio/restaurant_music.wav`
- `assets/audio/restaurant_door.wav`
- التعديلات المضافة إلى `fragment.glsl`
- نقاط الربط في `main.cpp`
- تحديث `UnderwaterWorld.vcxproj` و`.filters`

## ملفات لا ترفعها إلى GitHub

لا ترفع مجلد `.vs` أو ملفات البناء المؤقتة مثل `x64/Debug` و`x64/Release` وملفات `.obj` و`.pdb`. احتفظ بملفات `RuntimeDLLs` الموجودة ضمن المشروع لأنها ملفات تشغيل أصلية من أرشيف المشروع المرسل، ويستخدمها حدث Post-Build في إعداد Debug x64.

## Pull Request

في وصف الـPull Request اذكر باختصار:

- تمت إضافة مبنى المطعم وديكوراته الداخلية والساحة.
- تمت إضافة الزجاج الشفاف والـPoint Lights والخامات الإجرائية.
- تمت إضافة حركة الباب والمروحة والمؤثرات الصوتية.
- تمت إضافة التصادم ونقاط الربط مع الكاميرا والتضاريس.
- أرفق صوراً ونتائج اختبار القبول بعد تشغيل المشروع محلياً.

قبل الدمج، اسحب آخر تغييرات الفرع الرئيسي ثم عالج أي تعارض في `main.cpp` أو `fragment.glsl` أو `UnderwaterWorld.vcxproj` يدوياً، ولا تستبدل تغييرات بقية أعضاء الفريق دون مراجعتها.
