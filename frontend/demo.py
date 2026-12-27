"""Sample data for a temporary bookstore. Loaded only with --demo."""

BOOKS = [
    ("9787506365437", "活着", "余华", "小说|文学", "28.00", "24"),
    ("9787544270878", "解忧杂货店", "东野圭吾", "小说|推理", "39.50", "12"),
    ("9787020002207", "边城", "沈从文", "文学|小说", "26.00", "8"),
    ("9787208061644", "小王子", "圣埃克苏佩里", "童话|文学", "32.00", "17"),
    ("9787536692930", "三体", "刘慈欣", "科幻|小说", "42.00", "32"),
    ("9787101081155", "浮生六记", "沈复", "文学|随笔", "22.00", "4"),
    ("9787544253994", "百年孤独", "加西亚·马尔克斯", "小说|文学", "55.00", "6"),
    ("9787508630069", "乔布斯传", "沃尔特·艾萨克森", "传记|科技", "68.00", "0"),
    ("9787544777223", "瓦尔登湖", "梭罗", "自然|随笔", "36.00", "15"),
    ("9787532776771", "月亮与六便士", "毛姆", "小说|文学", "45.00", "11"),
    ("9787108041532", "目送", "龙应台", "随笔|文学", "35.00", "19"),
    ("9787532749454", "海边的卡夫卡", "村上春树", "小说|文学", "49.00", "3"),
]


def seed(store):
    store.execute("su", dict(user="root", password="sjtu"))
    for user, role in [("staff", "3"), ("reader", "1")]:
        store.execute("useradd", dict(user=user, username=user, password="demo", role=role))
    store.execute("su", dict(user="staff"))
    for isbn, name, author, keyword, price, stock in BOOKS:
        store.execute("select", dict(ISBN=isbn))
        store.execute("modify", dict(name=name, author=author, keyword=keyword, price=price))
        if stock != "0":
            store.execute("import", dict(quantity=stock, cost=str(int(stock) * 15)))
    store.execute("su", dict(user="reader"))
    for index in (2, 5, 1, 4):
        store.execute("buy", dict(ISBN=BOOKS[index][0], quantity="1"))
    for _ in range(3):
        store.execute("logout", {})
