# واجهة وحدة المطعم وعقد الصوت

## RestaurantScene

يتم إنشاء الكائن بعد إنشاء OpenGL context وتهيئة GLEW:

`RestaurantScene restaurant(worldPosition);`

أهم الدوال العامة:

| الدالة | الاستخدام |
|---|---|
| `Update(deltaTime)` | تحديث زاوية الباب والمروحة كل إطار |
| `ToggleDoor()` | تبديل حالة الباب |
| `ToggleFan()` | تشغيل/إيقاف المروحة |
| `IsNearDoor(position, distance)` | منع تفعيل الباب/المروحة من مكان بعيد |
| `IsInSoundZone(position, distance)` | التحقق من وجود اللاعب ضمن نطاق المطعم |
| `CollidesWithPlayer(position, radius)` | فحص الجدران والباب والأثاث وبعض عناصر الساحة |
| `GetPlayerFloorHeight(x,z,terrainHeight)` | حساب ارتفاع سطح أرضية المطعم والساحة |
| `UploadLights(shader)` | رفع مواضع وألوان وقوى الأضواء السبعة |
| `DrawShadow(depthShader)` | رسم الهندسة المعتمة في تمرير الظلال |
| `DrawOpaque(shader)` | رسم المبنى والأثاث والساحة في تمرير اللون |
| `DrawTransparent(shader,cameraPosition)` | رسم ألواح الزجاج بترتيب خلفي-أمامي |
| `Shutdown()` | تحرير VAO/VBO قبل تدمير OpenGL context |

## RestaurantAudio

يتم فتح ملفات WAV مرة واحدة عند بداية المشهد:

`Initialize(L"assets/audio/restaurant_music.wav", L"assets/audio/restaurant_door.wav")`

ثم تستخدم الدوال التالية:

- `PlayBackground()` لبدء موسيقى الخلفية بالتكرار.
- `StopBackground()` لإيقافها.
- `ToggleBackground()` أو `SetBackgroundEnabled(bool)` للتحكم بها.
- `PlayDoor()` لتشغيل صوت الباب.
- `Shutdown()` لإغلاق أجهزة MCI والملفات المفتوحة.

## التوافق مع مدير صوت عام

حالياً لا يحتوي المشروع الأساسي المستلم على `SoundManager`، لذلك تم تنفيذ `RestaurantAudio` مستقلاً. عند دمج مدير الصوت الذي يكتبه الشخص الرابع، تكون نقاط الاستبدال محصورة في استدعاءات `restaurantAudio` داخل `main.cpp`، بينما تبقى هندسة المطعم وحركة الباب كما هي. يمكن تمرير حدث مثل `DoorOpened` أو `DoorClosed` إلى مدير الصوت الموحد بدلاً من استدعاء `PlayDoor()` مباشرة.

## ترتيب التحديث والرسم

1. `restaurant.Update(deltaTime)` مرة في كل إطار.
2. `restaurant.CollidesWithPlayer(...)` ضمن فحص حركة الكاميرا.
3. `restaurant.DrawShadow(depthShader)` أثناء تمرير الظلال.
4. `restaurant.UploadLights(shader)` قبل الرسم الملون.
5. `restaurant.DrawOpaque(shader)` بعد أجسام البيئة المعتمة.
6. `restaurant.DrawTransparent(shader, activeViewPos)` في نهاية تمرير اللون، بعد الماء في ترتيب الرسم الحالي.
7. `restaurant.Shutdown()` و`restaurantAudio.Shutdown()` قبل `glfwTerminate()`.
