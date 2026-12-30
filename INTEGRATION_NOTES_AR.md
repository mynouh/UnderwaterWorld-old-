# ملاحظات الدمج مع بقية المجموعة

## ملكية الملفات

الملفات الجديدة الخاصة بالشخص الثاني:
- `RestaurantScene.h/.cpp`
- `RestaurantAudio.h/.cpp`
- `assets/audio/restaurant_music.wav`
- `assets/audio/restaurant_door.wav`
- التعديلات الإضافية في `fragment.glsl`

## نقاط الربط مع الشخص الأول

- تبقى `Camera`, `Terrain`, `Water`, `Lighting` و`Shader` ملك ملفاتها الحالية.
- الوحدة تستقبل موقعها العالمي عند الإنشاء ولا تغيّر الكاميرا العامة.
- موضع الوحدة في النسخة المتكاملة هو `(0.0, TerrainHeight(0.5,18)+0.4,18)`، وهو قريب من موضع بدء الكاميرا.
- `GetPlayerFloorHeight` ينسّق مستوى أرضية الساحة مع دالة ارتفاع التضاريس خارجها.

## نقاط الربط مع الشخص الرابع

- `CollidesWithPlayer` يوفر فحصاً أولياً لجدران المبنى والأثاث الأساسي.
- `IsNearDoor` يساعد على تقييد التفاعل بالمدخل.
- `RestaurantAudio` يقدم `PlayDoor`, `PlayBackground`, `StopBackground`, `SetBackgroundEnabled` و`Shutdown`.
- عند دمج مدير صوت عام لاحقاً، يمكن استبدال استدعاءات `RestaurantAudio` في main دون تعديل هندسة المطعم.
- لا يوجد نظام صوت ثانٍ داخل `main.cpp` غير واجهة الوحدة.

## ترتيب الرسم المطلوب

1. تمرير الظلال: `restaurant.DrawShadow(depthShader)`.
2. تمرير اللون: `restaurant.UploadLights(shader)` ثم `restaurant.DrawOpaque(shader)`.
3. رسم الماء وفق نظام المشروع الحالي.
4. في آخر تمرير اللون: `restaurant.DrawTransparent(shader, camera.Position)`.

## GitHub

فرع مقترح: `feature/person2-restaurant-plaza`

Commits مقترحة:
1. `feat(person2): add restaurant and plaza geometry`
2. `feat(person2): add glass, procedural materials and point lights`
3. `feat(person2): animate restaurant door and ceiling fan`
4. `feat(person2): add restaurant ambience and door audio`
5. `test(person2): add integration and acceptance notes`
