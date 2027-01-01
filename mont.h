/// Типы объектов
enum {
    PLAYER_ID,		/// Игрок
    SKULL_ID,		/// Череп
    SPIDER_ID,		/// Паук
    SNAKE_ID,		/// Змея
    JEWEL_ID,		/// Драгоценность
    RED_DOOR_ID,       	/// Красная дверь
    BLUE_DOOR_ID,       /// Синия дверь
    CYAN_DOOR_ID,       /// Голубая дверь
    RED_KEY_ID,		/// Красный ключ
    BLUE_KEY_ID,        /// Синий ключ
    CYAN_KEY_ID,        /// голубой ключ
    SWORD_ID,		/// Меч
    TORCH_ID,		/// Факел
    AMULET_ID,		/// Амулет
    TRACK_ID,           /// Конвеер
    PLATFORM_ID,        /// Исчезающая платформа
    LASER_GATE_ID,      /// Лазерные ворота
    NUM_OBJECTS
};

/// Идентификаторы состояний всех объектов.
enum {
    /// Состояния игрока
    PLAYER_STAND_RIGHT,		/**< стоит вправо */
    PLAYER_STAND_LEFT,		/**< стоит влево */
    PLAYER_WALK_RIGHT,		/**< идет вправо */
    PLAYER_WALK_LEFT,		/**< идет влево */
    PLAYER_JUMP_RIGHT,		/**< прыжок вправо */
    PLAYER_JUMP_LEFT,		/**< прыжок влево */
    PLAYER_LADDER,		/**< лезет по лестнице */
    PLAYER_ROPE,		/**< лезет по веревке */
    PLAYER_FIRE,		/**< попадал в огонь */
    PLAYER_ENEMY,		/**< касается врага и лазерных ворот */
    PLAYER_SPLAT,		/**< упал с большой высоты */
    /// Череп
    SKULL_LEFT,			/**< катится влево */
    SKULL_RIGHT,		/**< катится вправо */
    SKULL_STAND,		/**< стоит вертикально */
    /// Паук
    SPIDER_HORIZ,		/**< Паук движется по горизонтали */
    SPIDER_VERT,		/**< Паук движется по вертикали */
    /// Змейка
    SNAKE_LEFT,        /**< Змейка смотрит налево */
    SNAKE_RIGHT,        /**< Змейка смотрит налево */
    /// Предметы
    ITEM_BLUE_KEY,		/**< Синий ключ */
    ITEM_RED_KEY,		/**< Красный ключ */
    ITEM_CYAN_KEY,		/**< Голубой ключ */
    ITEM_TORCH,			/**< Факел */
    ITEM_SWORD,			/**< Меч */
    ITEM_AMULET,		/**< Амулет */
    ITEM_JEWEL, 		/**< Драгоценность */
    /// Препятствия
    TRACK,           /// Конвеер
    PLATFORM,        /// Исчезающая платформа
    LASER_GATE,      /// Лазерные ворота
    RED_DOOR,        /// Красная дверь
    BLUE_DOOR,       /// Синия дверь
    CYAN_DOOR,       /// Голубая дверь
    OPEN_DOOR,       /// Открытая дверь
};

#define SKULL_SPEED 2 // Скорость черепа
#define SPIDER_SPEED 2 // Скорость паука
#define PLAYER_FIRE_SPEED -4 // Скорость вертикального движения игрока после попадания в огонь
#define PLAYER_SIZE 3 // Размер игрока в тайлах
#define PLAYER_SPEED 4 // Скорость игрока
#define PLAYER_ACC 1 // Ускорение игрока при прыжке

#define TILE_SIZE 32		/**< размер тайла */
#define MAX_FLOOR 10		/**< число этажей */
#define MAX_ROOM 20		/**< максимально число комнат в этаже*/
#define LASER_GATE_HEIGHT 4	/**< Высота лазерных ворот в тайлах */
#define DOOR_HEIGHT 4	/**< Высота двери в тайлах */

#define CREATE_OBJECT(tx, ty, id, state) \
    object_t *o = create_object(id, vec3_create(tx * TILE_SIZE, ty * TILE_SIZE, 1), state);\
    map_add_object(m, o);    
    
/// Текущий этаж
extern int cur_floor;
/// Текущая комната
extern int cur_room;
