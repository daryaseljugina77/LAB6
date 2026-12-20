BEGIN;

-- Категории цветов
CREATE TABLE categories (
    category_id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name VARCHAR(100) NOT NULL UNIQUE
        CHECK (TRIM(name) <> '')
);

-- Поставщики
CREATE TABLE suppliers (
    supplier_id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    name VARCHAR(100) NOT NULL
        CHECK (TRIM(name) <> ''),
    city VARCHAR(100) NOT NULL
        CHECK (TRIM(city) <> ''),
    phone VARCHAR(20) NOT NULL
        CHECK (TRIM(phone) <> '')
);

-- Ассортимент цветов
CREATE TABLE flowers (
    flower_id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    category_id INTEGER NOT NULL,
    supplier_id INTEGER NOT NULL,
    name VARCHAR(100) NOT NULL
        CHECK (TRIM(name) <> ''),
    color VARCHAR(50) NOT NULL
        CHECK (TRIM(color) <> ''),
    price NUMERIC(10, 2) NOT NULL
        CHECK (price > 0 AND price <> 'NaN'::NUMERIC),

    FOREIGN KEY (category_id)
        REFERENCES categories(category_id),

    FOREIGN KEY (supplier_id)
        REFERENCES suppliers(supplier_id)
);

-- Покупатели
CREATE TABLE customers (
    customer_id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    full_name VARCHAR(150) NOT NULL
        CHECK (TRIM(full_name) <> ''),
    phone VARCHAR(20) NOT NULL UNIQUE
        CHECK (TRIM(phone) <> '')
);

-- Продажи цветов
CREATE TABLE sales (
    sale_id INTEGER GENERATED ALWAYS AS IDENTITY PRIMARY KEY,
    flower_id INTEGER NOT NULL,
    customer_id INTEGER NOT NULL,
    quantity INTEGER NOT NULL
        CHECK (quantity > 0),
    unit_price NUMERIC(10, 2) NOT NULL
        CHECK (unit_price > 0 AND unit_price <> 'NaN'::NUMERIC),
    sale_date DATE NOT NULL DEFAULT CURRENT_DATE,

    FOREIGN KEY (flower_id)
        REFERENCES flowers(flower_id),

    FOREIGN KEY (customer_id)
        REFERENCES customers(customer_id)
);

COMMIT;
