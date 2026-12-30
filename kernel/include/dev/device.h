#pragma once

#include <stdint.h>

typedef enum {
    DEV_NONE = 0,
    DEV_CPU,
    DEV_BLK
} dev_type;

typedef struct {
    dev_type    type;
    char        name[32];

    int         (*init)(void);
    int         (*probe)(struct device *dev);
    int         (*attach)(struct device *dev);
    int         (*detach)(struct device *dev);
    void        (*shutdown)(struct device *dev);

    void        *priv;
} driver;

typedef struct device {
    dev_type        type;
    uint64_t        caps;
    char            name[32];

    struct device   *parent;
    struct device   *sibling;
    struct device   *children;

    struct device   *next;
    struct device   *prev;

    void            *priv;

    driver          *drv;
} device;