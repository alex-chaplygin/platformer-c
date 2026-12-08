/// Структура карты
typedef struct {
    int map;
} map_t;

// создать карту на основе матрицы тайлов
// матрица - одномерный массив, где все тайлы идут по строкам
map_t *create_map(int *tiles);

// удалить карту, все объекты удаляются
void map_free(map_t *map);

// добавить объект на карту
void map_add_object(map_t *map, object_t *obj);

// удалить объект из карты
void map_remove_object(map_t *map, object_t *obj);

// обновить состояние объектов карты
void map_update(map_t *map);

// нарисовать карту
void map_draw(map_t *map);
