#!/usr/bin/python3

import pandas as pd
import matplotlib.pyplot as plt
from reportlab.lib.pagesizes import letter
from reportlab.pdfgen import canvas
import datetime
import argparse

def format_date (start_epoch, end_epoch):
    start = datetime.datetime.fromtimestamp(start_epoch)
    end = datetime.datetime.fromtimestamp(end_epoch)
    start_format = start.strftime("%d/%m/%Y %H:%M:%S")
    end_format = end.strftime("%d/%m/%Y %H:%M:%S")

    return start_format, end_format

def filter_sensor_by (df, type):
    filter = list(df['Sensor'] == type) 
    df_filter = df.loc [filter]
    return df_filter

def plot_generate (df, title):
    plt.plot (df['Date'].index, df['Value'])
    plt.xlabel ('Leitura')
    plt.ylabel ('Valor')
    plt.title (title)
    plt.savefig('{}.png'.format(title))

def pdf_generate (df, pdf_filename, title, unit):
    c = canvas.Canvas('{}.pdf'.format(pdf_filename), pagesize=letter)
    c.setFont("Helvetica-Bold", 20)
    c.drawString (50, 750, "Relatório de {}".format(title))
    c.drawImage('{}.png'.format(title), 50, 400, width=500, height=300)

    start, end = format_date (df['Date'].iloc[0], df['Date'].iloc[-1])

    c.setFont("Helvetica-Oblique", 14)
    text = 'Registros analisados: {}'.format (df.shape[0])
    c.drawString (50, 370, text)
    text = 'Relatório de {} no período: {} a {}'.format (title, start, end)
    c.drawString (50, 350, text)
    text = 'Média de {} no período: {} {}'.format(title, round(df.Value.mean(), 2), unit)
    c.drawString (50, 330, text)
    text = '{} máxima atingida: {} {}'.format(title, round(df.Value.max(), 2), unit)
    c.drawString (50, 310, text)
    text = '{} mínima atingida: {} {}'.format(title, round(df.Value.min(), 2), unit)
    c.drawString (50, 290, text)
    c.setTitle(pdf_filename)
    c.save()
    c.init_graphics_state()

def report_generate (sensor_type, csv_file, pdf_filename, title, unit):

    df_all = pd.read_csv (csv_file, sep=',')
    df_all.columns = ['Sensor', 'Value', 'Date']

    df = filter_sensor_by (df_all, sensor_type)
    plot_generate (df, '{}'.format(title))

    pdf_generate (df, pdf_filename, title, unit)


parser = argparse.ArgumentParser(description='Gerador de Relatório WSIOT')

# Adicionar os argumentos desejados
parser.add_argument('type',  type=int, help='Tipo do sensor que será utilizado para gerar o relatório 1=Temperatura, 2=Umidade, 3=Pressão')
parser.add_argument('csv',   type=str, help='Nome do arquivo csv lido para a geração do relatório')
parser.add_argument('pdf',   type=str, help='Nome do arquivo pdf para o relatório gerado')
parser.add_argument('title', type=str, help='Título do Relatório')
parser.add_argument('unit',  type=str, help='Unidade do sensor')

args = parser.parse_args()

# Acessar os argumentos fornecidos
sensor_type = args.type
csv= args.csv
pdf = args.pdf
title = args.title
unit = args.unit

report_generate (sensor_type, csv_file=csv, pdf_filename=pdf,title=title, unit=unit)