FROM solidcris/production

WORKDIR /app

COPY ./binary/concentrator .

ENV PORT=1234

EXPOSE ${PORT}

ENTRYPOINT ["./concentrator"]