FROM solidcris/production:1.0.4

WORKDIR /app

COPY ./binary/concentrator .

ENV PORT=1234

EXPOSE ${PORT}

ENTRYPOINT ["./concentrator"]