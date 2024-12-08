order = "123+321"
# 使用列表推导式提取数字字符并转换为整数
digits = [int(char) for char in order if char.isdigit()]

# 将数字按照每3个一组存到二维数组里
color_id = [digits[i:i + 3] for i in range(0, len(digits), 3)]
print(color_id[0])